// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Abilities/HNKGameplayAbility_RagdollAttack.h"

// HONK Includes
#include "Character/HNKCharacter.h"
#include "GAS/HNKGameplayTags.h"
#include "Player/HNKPlayerCharacter.h"
#include "Player/HNKPlayerState.h"

// Engine Includes
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

#define COLLISION_MELEE ECC_GameTraceChannel2

static TAutoConsoleVariable<bool> CVarShowRagdollSweeps(TEXT("hnk.ShowRagdollSweeps"), false, TEXT("Enables debug draws for ragdooll sweeps."));

UHNKGameplayAbility_RagdollAttack::UHNKGameplayAbility_RagdollAttack()
{
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateNo;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ServerOnly;
	
	bActivateWhenGranted = true;
}

void UHNKGameplayAbility_RagdollAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	FOnGameplayEffectTagCountChanged& RagdollTagChangedEvent = ASC->RegisterGameplayTagEvent(HNKGameplayTags::Effect_Status_Ragdoll, EGameplayTagEventType::NewOrRemoved);
	RagdollTagChangedEvent.AddUObject(this, &UHNKGameplayAbility_RagdollAttack::HandleRagdollTagChanged);
}

void UHNKGameplayAbility_RagdollAttack::HandleRagdollTagChanged(const FGameplayTag GameplayTag, int32 NewCount)
{
	bool bIsRagdolling = NewCount > 0;
	
	if (bIsRagdolling)
	{
		StartSweeping();
	}
	else
	{
		StopSweeping();
	}
}

void UHNKGameplayAbility_RagdollAttack::StartSweeping()
{
	UWorld* World = GetWorld();	
	if (!World)
	{
		return;
	}
	
	if (!SweepingTimerHandle.IsValid())
	{
		World->GetTimerManager().SetTimer(SweepingTimerHandle, this, &UHNKGameplayAbility_RagdollAttack::TrySweepRagdoll, RagdollSweepInterval, true);
		
		IgnoreActors.Reset();
		
		AHNKCharacter* AvatarCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
		if (!AvatarCharacter)
		{
			return;
		}
	
		USkeletalMeshComponent* MeshComponent = AvatarCharacter->GetMesh();
		if (!MeshComponent)
		{
			return;
		}
			
		CachedSweepTransform = MeshComponent->GetComponentTransform();
		if (SweepOriginSocketName != NAME_None)
		{
			CachedSweepTransform = MeshComponent->GetSocketTransform(SweepOriginSocketName, RTS_World);
		}
	}
}

void UHNKGameplayAbility_RagdollAttack::StopSweeping()
{
	UWorld* World = GetWorld();	
	if (!World)
	{
		return;
	}
	
	if (SweepingTimerHandle.IsValid())
	{
		World->GetTimerManager().ClearTimer(SweepingTimerHandle);
		SweepingTimerHandle.Invalidate();
	}
}

void UHNKGameplayAbility_RagdollAttack::TrySweepRagdoll()
{
	if (!HasAuthority(&CurrentActivationInfo))
	{
		return;
	}
	
	AHNKCharacter* AvatarCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
	if (!AvatarCharacter)
	{
		return;
	}
	
	USkeletalMeshComponent* MeshComponent = AvatarCharacter->GetMesh();
	if (!MeshComponent)
	{
		return;
	}
	
	FTransform PreviousSweepTransform = CachedSweepTransform;
	
	CachedSweepTransform = MeshComponent->GetComponentTransform();
	if (SweepOriginSocketName != NAME_None)
	{
		CachedSweepTransform = MeshComponent->GetSocketTransform(SweepOriginSocketName, RTS_World);
	}
	
	// Make sure ragdoll is moving fast enough to trigger a sweep hit
	float DistSq = FVector::DistSquared(PreviousSweepTransform.GetLocation(), CachedSweepTransform.GetLocation()) / RagdollSweepInterval;
	if (DistSq < RequiredSpeedForSweep * RequiredSpeedForSweep)
	{
		return;
	}
	
	const FVector PrevBoxCenter = PreviousSweepTransform.GetLocation();
    
	const FVector BoxCenter = CachedSweepTransform.GetLocation();
	const FVector BoxExtent = SweepHalfExtent;
	const FQuat BoxRotation = UKismetMathLibrary::FindLookAtRotation(PrevBoxCenter, BoxCenter).Quaternion();
	
	EDrawDebugTrace::Type DrawDebugType = CVarShowRagdollSweeps.GetValueOnAnyThread() ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None;
	
	FHitResult HitResult;
	if (UKismetSystemLibrary::BoxTraceSingle(this, PrevBoxCenter, BoxCenter, BoxExtent, BoxRotation.Rotator(), UEngineTypes::ConvertToTraceType(COLLISION_MELEE), false, IgnoreActors, DrawDebugType, HitResult, true, FLinearColor::Red, FLinearColor::Green, 3.f))
	{
		if (HitResult.GetActor())
		{
			IgnoreActors.Add(HitResult.GetActor());
		}
		
		if (IsValidSweepHit(HitResult))
		{
			HandleSweepHit(HitResult);
		}
	}
}

bool UHNKGameplayAbility_RagdollAttack::IsValidSweepHit(const FHitResult& HitResult)
{
	AActor* HitActor = HitResult.GetActor();
	if (!HitActor)
	{
		return false;
	}
		
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor);
	if (!TargetASC)
	{
		return false;
	}
	
	if (TargetASC->HasMatchingGameplayTag(HNKGameplayTags::Effect_Status_Ragdoll))
	{
		return false;
	}
	
	return true;
}

void UHNKGameplayAbility_RagdollAttack::HandleSweepHit(const FHitResult& HitResult)
{
	
	UAbilitySystemComponent* OwnerASC = GetAbilitySystemComponentFromActorInfo();
	if (!OwnerASC)
	{
		return;
	}
	
	AHNKCharacter* AvatarCharacter = Cast<AHNKCharacter>(GetAvatarActorFromActorInfo());
	if (!AvatarCharacter)
	{
		return;
	}
	
	AActor* HitActor = HitResult.GetActor();
	if (!HitActor)
	{
		return;
	}
		
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor);
	if (!TargetASC)
	{
		return;
	}
	
	// Adding this so the hit character is always launched away from the attacker.
	// Might consider adding a checkbox for this.
	FHitResult FakeHitResult = HitResult;
	FakeHitResult.TraceStart = AvatarCharacter->GetActorLocation();
	
	FGameplayEffectContextHandle EffectContextHandle = MakeEffectContext(CurrentSpecHandle, CurrentActorInfo);
	EffectContextHandle.AddHitResult(FakeHitResult);
	
	for (TSubclassOf<UGameplayEffect> EffectClass : HitEffects)
	{
		OwnerASC->ApplyGameplayEffectToTarget(EffectClass.GetDefaultObject(), TargetASC, UGameplayEffect::INVALID_LEVEL, EffectContextHandle);
	}
	
	AHNKPlayerState* OwnerPlayerState = AvatarCharacter->GetPlayerState<AHNKPlayerState>();
	if (IsValid(OwnerPlayerState))
	{
		OwnerPlayerState->TryTriggerGag(OwnerGagData);
	}
	
	if (AHNKPlayerCharacter* TargetCharacter = Cast<AHNKPlayerCharacter>(HitActor))
	{
		if (AHNKPlayerState* TargetPlayerState = Cast<AHNKPlayerState>(TargetCharacter->GetPlayerState()))
		{
			TargetPlayerState->TryTriggerGag(TargetGagData);
		}
	}
}


