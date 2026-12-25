// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Abilities/HNKGameplayAbility_FireProjectile.h"

// HONK Includes
#include "Character/HNKCharacter.h"
#include "GAS/HNKGameplayTags.h"
#include "Inventory/HNKInventoryStatics.h"
#include "Inventory/Equipment/HNKEquipmentAttachment.h"
#include "Inventory/Equipment/HNKEquipmentComponent.h"
#include "Inventory/Equipment/HNKEquipmentInstance.h"
#include "Player/HNKPlayerCharacter.h"

// Engine Includes
#include "Abilities/GameplayAbilityTargetActor_SingleLineTrace.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Inventory/Projectile/HNKProjectile.h"
#include "Inventory/Projectile/HNKProjectileFireComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

UHNKGameplayAbility_FireProjectile::UHNKGameplayAbility_FireProjectile()
{
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void UHNKGameplayAbility_FireProjectile::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	AHNKCharacter* OwnerCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
	if (!OwnerCharacter)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	APlayerController* OwnerController = OwnerCharacter->GetController<APlayerController>();
	if (!OwnerController)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	UAnimInstance* AnimInstance = ActorInfo->GetAnimInstance();
	if (!AnimInstance)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	bMontageCompleted = false;
	FireProjectileState = FPS_AwaitingDispatch;
	
	// Play montage
	if (Montage)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, Montage);
		MontageTask->OnCompleted.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::HandleMontageCompleted);
		MontageTask->OnCancelled.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::HandleMontageCancelledOrInterrupted);
		MontageTask->OnInterrupted.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::HandleMontageCancelledOrInterrupted);
		MontageTask->ReadyForActivation();
		
		AnimInstance->OnPlayMontageNotifyBegin.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::HandleMontageNotifyBegin);
	}
	else
	{
		bMontageCompleted = true;
		DispatchTargetData();
	}
}

void UHNKGameplayAbility_FireProjectile::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (UAnimInstance* AnimInstance = CurrentActorInfo->GetAnimInstance())
	{
		AnimInstance->OnPlayMontageNotifyBegin.RemoveDynamic(this, &UHNKGameplayAbility_FireProjectile::HandleMontageNotifyBegin);
	}
	
	if (bEnableAttachmentVisibilityOnEnd)
	{
		AHNKCharacter* OwnerCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
		if (!OwnerCharacter)
		{
			return;
		}
	
		if (UHNKEquipmentComponent* EquipmentComponent = UHNKInventoryStatics::GetEquipmentComponentFromActor(OwnerCharacter))
		{
			if (OwnerCharacter->HasAuthority())
			{
				EquipmentComponent->Multicast_SetEquipmentAttachmentVisibility(HNKGameplayTags::Equipment_Slot_MainHand, true);
			}
		}
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UHNKGameplayAbility_FireProjectile::HandleMontageNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload)
{
	if (FireProjectileState != FPS_AwaitingDispatch)
	{
		return;
	}
	
	if (FireNotifyName == NAME_None || NotifyName == FireNotifyName)
	{
		DispatchTargetData();
	}
}

void UHNKGameplayAbility_FireProjectile::HandleMontageCompleted()
{
	if (FireProjectileState == FPS_ProjectileFired)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
		return;
	}
	
	bMontageCompleted = true;
	
	DispatchTargetData();
}

void UHNKGameplayAbility_FireProjectile::HandleMontageCancelledOrInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UHNKGameplayAbility_FireProjectile::DispatchTargetData()
{
	if (FireProjectileState != FPS_AwaitingDispatch)
	{
		return;
	}
	
	AHNKCharacter* OwnerCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
	if (!OwnerCharacter)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	
	APlayerController* OwnerController = OwnerCharacter->GetController<APlayerController>();
	if (!OwnerController)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	
	FireProjectileState = FPS_AwaitingTargetData;
	
	TSubclassOf<AGameplayAbilityTargetActor> TargetActorClass = AGameplayAbilityTargetActor_SingleLineTrace::StaticClass();
	
	// Need to use TargetData so clients can provide aim direction to the server
	UAbilityTask_WaitTargetData* AbilityTask = UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::Instant, TargetActorClass);
	AbilityTask->ValidData.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::TargetDataReady);
	AbilityTask->Cancelled.AddDynamic(this, &UHNKGameplayAbility_FireProjectile::TargetDataCancelled);
	
	AGameplayAbilityTargetActor* TargetActor = nullptr;
	if (AbilityTask->BeginSpawningActor(this, TargetActorClass,TargetActor))
	{
		if (AGameplayAbilityTargetActor_SingleLineTrace* TargetActorSingleLineTrace = Cast<AGameplayAbilityTargetActor_SingleLineTrace>(TargetActor))
		{
			// Start calculating spawn transform
			FVector CameraLocation = FVector::ZeroVector;
			FRotator CameraRotation = FRotator::ZeroRotator;
			OwnerController->GetPlayerViewPoint(CameraLocation, CameraRotation);
		
			// Adding an extra 2000.f to account for the camera distance
			FVector AimLocation = CameraLocation + UKismetMathLibrary::GetForwardVector(CameraRotation) * (MaxRange + 2000.f);
			FTransform SpawnTransform = FTransform::Identity;
			GetSpawnTransform(AimLocation, SpawnTransform);
			
			// Provide SpawnTransform and MaxRan to TargetActor so it can perform the line trace
			TargetActorSingleLineTrace->StartLocation.LocationType = EGameplayAbilityTargetingLocationType::LiteralTransform;
			TargetActorSingleLineTrace->StartLocation.LiteralTransform = SpawnTransform;
			TargetActorSingleLineTrace->MaxRange = MaxRange;
		
			AbilityTask->FinishSpawningActor(this, TargetActor);
		}
	}
	
	// Activate task on both server and client
	if (AbilityTask)
	{
		AbilityTask->ReadyForActivation();
	}
}

void UHNKGameplayAbility_FireProjectile::GetSpawnTransform(const FVector& InAimLocation, FTransform& OutSpawnTransform) const
{
	AHNKCharacter* OwnerCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
	if (!OwnerCharacter)
	{
		return;
	}
	
	if (UHNKEquipmentComponent* EquipmentComponent = UHNKInventoryStatics::GetEquipmentComponentFromActor(OwnerCharacter))
	{
		if (UHNKEquipmentInstance* EquipmentInstance = EquipmentComponent->FindEquipmentInSlot(HNKGameplayTags::Equipment_Slot_MainHand))
		{
			if (EquipmentInstance->AttachmentActor)
			{
				EquipmentInstance->AttachmentActor->GetProjectileSpawnTransform(OutSpawnTransform);
			}
		}
	}
	
	if (AHNKProjectile* ProjectileCDO = ProjectileClass.GetDefaultObject())
	{
		UGameplayStatics::FSuggestProjectileVelocityParameters VelocityParams = UGameplayStatics::FSuggestProjectileVelocityParameters(this, OutSpawnTransform.GetLocation(), InAimLocation, ProjectileCDO->GetProjectileMovementComponent()->InitialSpeed);
		VelocityParams.bFavorHighArc = false;
		VelocityParams.TraceOption = ESuggestProjVelocityTraceOption::DoNotTrace;

		if (USphereComponent* SphereComponent = ProjectileCDO->GetCollisionComponent())
		{
			VelocityParams.CollisionRadius = SphereComponent->GetScaledSphereRadius();
		}
		
		if (UProjectileMovementComponent* ProjectileMove = ProjectileCDO->GetProjectileMovementComponent())
		{
			VelocityParams.OverrideGravityZ = ProjectileMove->GetGravityZ();
		}
		
		FVector SuggestedVelocity;
		if (UGameplayStatics::SuggestProjectileVelocity(VelocityParams, SuggestedVelocity))
		{
			FVector AimDir = SuggestedVelocity.GetSafeNormal();
			OutSpawnTransform.SetRotation(AimDir.ToOrientationQuat());
		}
		else
		{
			FVector AimDir = (InAimLocation - OutSpawnTransform.GetLocation()).GetSafeNormal();
			OutSpawnTransform.SetRotation(AimDir.ToOrientationQuat());
		}
	}
}

void UHNKGameplayAbility_FireProjectile::TargetDataReady(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (const FGameplayAbilityTargetData* TargetData = TargetDataHandle.Get(0))
	{
		FTransform SpawnTransform = TargetData->GetOrigin();
		GetSpawnTransform(TargetData->GetEndPoint(), SpawnTransform);
		
		if (AHNKPlayerCharacter* PlayerCharacter = Cast<AHNKPlayerCharacter>(GetAvatarActorFromActorInfo()))
		{
			if (UHNKProjectileFireComponent* ProjectileFireComponent = PlayerCharacter->GetProjectileFireComponent())
			{
				if (PlayerCharacter->HasAuthority())
				{
					ProjectileFireComponent->Multicast_SpawnProjectile(ProjectileClass, SpawnTransform);
				}
				else
				{
					ProjectileFireComponent->SpawnProjectile(ProjectileClass, SpawnTransform);
				}
				
				FireProjectileState = FPS_ProjectileFired;
			}
		}
	}
	
	if (bMontageCompleted)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}

void UHNKGameplayAbility_FireProjectile::TargetDataCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
