// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/HNKPlayerCharacter.h"

// HONK Includes
#include "Gameplay/HNKGameplayStatics.h"
#include "Gameplay/Interaction/HNKInteractionSourceComponent.h"
#include "Inventory/HNKInventoryComponent.h"
#include "Inventory/Equipment/HNKEquipmentComponent.h"
#include "Inventory/Projectile/HNKProjectileFireComponent.h"
#include "Player/HNKPlayerState.h"
#include "Save/HNKSaveGame_Player.h"
#include "Save/HNKSaveGameSubsystem.h"

// Engine Includes
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"

AHNKPlayerCharacter::AHNKPlayerCharacter(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	if (USkeletalMeshComponent* MyMesh = GetMesh())
	{
		MyMesh->SetGenerateOverlapEvents(true);
	}
	
	HairMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HairMesh"));
	HairMesh->SetupAttachment(GetMesh());
	
	PhysicalAnimationComponent = CreateDefaultSubobject<UPhysicalAnimationComponent>(TEXT("PhysicalAnimationComponent"));
	PhysicalAnimationComponent->SetSkeletalMeshComponent(GetMesh());
	
	InteractionSourceComponent = CreateDefaultSubobject<UHNKInteractionSourceComponent>(TEXT("InteractionSourceComponent"));
	
	InventoryComponent = CreateDefaultSubobject<UHNKInventoryComponent>(TEXT("InventoryComponent"));
	
	EquipmentComponent = CreateDefaultSubobject<UHNKEquipmentComponent>(TEXT("EquipmentComponent"));
	
	ProjectileFireComponent = CreateDefaultSubobject<UHNKProjectileFireComponent>(TEXT("ProjectileFireComponent"));
}

void AHNKPlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AHNKPlayerCharacter, RagdollData);
}

void AHNKPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	TryInitPlayerCosmetics();
}


void AHNKPlayerCharacter::OnRep_Controller()
{
	Super::OnRep_Controller();
	
	TryInitPlayerCosmetics();
}

void AHNKPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{	
		for (const FHNKAbilityInputBinding& Binding : AbilityInputBindings)
		{
			if (Binding.InputAction && Binding.AbilityTag.IsValid())
			{
				Input->BindAction(Binding.InputAction, ETriggerEvent::Started, this, &AHNKPlayerCharacter::Input_AbilityPressed, Binding.AbilityTag);
				Input->BindAction(Binding.InputAction, ETriggerEvent::Completed, this, &AHNKPlayerCharacter::Input_AbilityReleased, Binding.AbilityTag);
			}
		}
		
		Input->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &AHNKPlayerCharacter::Input_Move);
		Input->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &AHNKPlayerCharacter::Input_Look);
		Input->BindAction(JumpInputAction, ETriggerEvent::Started, this, &AHNKPlayerCharacter::Input_JumpStarted);
		Input->BindAction(JumpInputAction, ETriggerEvent::Completed, this, &AHNKPlayerCharacter::Input_JumpReleased);
		Input->BindAction(RagdollInputAction, ETriggerEvent::Triggered, this, &AHNKPlayerCharacter::Input_Ragdoll);
	}
}

UHNKInteractionSourceComponent* AHNKPlayerCharacter::GetInteractionSourceComponent() const
{
	return InteractionSourceComponent;
}

UHNKInventoryComponent* AHNKPlayerCharacter::GetInventoryComponent() const
{
	return InventoryComponent;
}

UHNKEquipmentComponent* AHNKPlayerCharacter::GetEquipmentComponent() const
{
	return EquipmentComponent;
}

void AHNKPlayerCharacter::SetAnimationOverrides(const FHNKAnimationOverrides& InAnimationOverrides)
{
	AnimationOverrides = InAnimationOverrides;
	
	if (HasAuthority())
	{
		OnRep_AnimationOverrides();
	}
}

void AHNKPlayerCharacter::ClearAnimationOverrides()
{
	AnimationOverrides = FHNKAnimationOverrides();
	
	if (HasAuthority())
	{
		OnRep_AnimationOverrides();
	}
}

void AHNKPlayerCharacter::LaunchRagdoll(const FVector& InRagdollLaunchVelocity)
{
	RagdollData.RagdollLaunchVelocity = InRagdollLaunchVelocity;
	RagdollData.bIsInRagdoll = true;
	OnRep_RagdollProperties(); // Call this for the server
	
	if (RagdollStatusEffect && !ActiveRagdollStatusEffect.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
		{
			FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
			ActiveRagdollStatusEffect = ASC->ApplyGameplayEffectToSelf(RagdollStatusEffect.GetDefaultObject(), 1.f, ContextHandle);
		}
	}
	
	bCanRecoverFromRagdoll = false;
	GetWorldTimerManager().SetTimer(RagdollRecoverTimerHandle, this, &AHNKPlayerCharacter::RagdollRecoverTimeEnd, 1.f);
}

bool AHNKPlayerCharacter::CanMove()
{
	return !RagdollData.bIsInRagdoll;
}

bool AHNKPlayerCharacter::CanJump()
{
	return true;
}

void AHNKPlayerCharacter::Input_AbilityPressed(FGameplayTag AbilityTag)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const int32 InputID = UHNKGameplayStatics::AbilityTagToInputID(AbilityTag);
		ASC->AbilityLocalInputPressed(InputID);
	}
}

void AHNKPlayerCharacter::Input_AbilityReleased(FGameplayTag AbilityTag)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const int32 InputID = UHNKGameplayStatics::AbilityTagToInputID(AbilityTag);
		ASC->AbilityLocalInputReleased(InputID);
	}
}

void AHNKPlayerCharacter::Input_Move(const FInputActionValue& Value)
{
	const FVector MovementVector = Value.Get<FVector>();
	
	if (CanMove())
	{
		FRotator ControlRotationZ = GetControlRotation();
		ControlRotationZ.Pitch = 0.f;
	
		AddMovementInput(UKismetMathLibrary::GetRightVector(ControlRotationZ), MovementVector.Y);
		AddMovementInput(UKismetMathLibrary::GetForwardVector(ControlRotationZ), MovementVector.X);
	}
}

void AHNKPlayerCharacter::Input_Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	
	AddControllerPitchInput(-LookVector.Y);
	AddControllerYawInput(LookVector.X);
}

void AHNKPlayerCharacter::Input_JumpStarted(const FInputActionValue& Value)
{
	if (CanJump())
	{
		if (RagdollData.bIsInRagdoll)
		{
			Server_TryStopRagdoll();
		}
		else
		{
			Jump();
		}
	}
}

void AHNKPlayerCharacter::Input_JumpReleased(const FInputActionValue& Value)
{
	StopJumping();
}

void AHNKPlayerCharacter::Input_Ragdoll(const FInputActionValue& Value)
{
	if (!RagdollData.bIsInRagdoll)
	{
		if (UCapsuleComponent* MyCapsule = GetCapsuleComponent())
		{
			FVector RagdollVelocity = MyCapsule->GetComponentVelocity();

			Server_StartRagdoll(RagdollVelocity);
			
			if (!HasAuthority())
			{
				StartRagdoll(RagdollVelocity);
			}
		}
	}
}

void AHNKPlayerCharacter::Server_StartRagdoll_Implementation(const FVector& InRagdollLaunchVelocity)
{
	UKismetSystemLibrary::PrintString(this, "RAGDOLL");
	
	StartRagdoll(InRagdollLaunchVelocity);
}

void AHNKPlayerCharacter::StartRagdoll(const FVector& InRagdollLaunchVelocity)
{
	if (!RagdollData.bIsInRagdoll)
	{
		if (HasAuthority())
		{
			TriggerRagdollGag();
		}
		
		LaunchRagdoll(InRagdollLaunchVelocity);
	}
}

void AHNKPlayerCharacter::Server_TryStopRagdoll_Implementation()
{
	TryStopRagdoll();
}

void AHNKPlayerCharacter::TryStopRagdoll()
{
	if (RagdollData.bIsInRagdoll && bCanRecoverFromRagdoll)
	{
		if (HasAuthority())
		{
			StopRagdoll();
		}
		else
		{
			Server_TryStopRagdoll();
			StopRagdoll();
		}
	}
}

void AHNKPlayerCharacter::StopRagdoll()
{
	if (HasAuthority())
	{
		if (RagdollStatusEffect && ActiveRagdollStatusEffect.IsValid())
		{
			if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
			{
				ASC->RemoveActiveGameplayEffect(ActiveRagdollStatusEffect);
				ActiveRagdollStatusEffect.Invalidate();
			}
		}
	}
	
	RagdollData.bIsInRagdoll = false;
	RagdollData.RagdollLaunchVelocity = FVector::ZeroVector;
	OnRep_RagdollProperties(); // Call this for the server
}

void AHNKPlayerCharacter::RagdollRecoverTimeEnd()
{
	bCanRecoverFromRagdoll = true;
}

void AHNKPlayerCharacter::OnRep_RagdollProperties()
{
	BP_RagdollPropertiesChanged();
}

void AHNKPlayerCharacter::TriggerRagdollGag()
{
	if (AHNKPlayerState* MyPlayerState = GetPlayerState<AHNKPlayerState>())
	{
		MyPlayerState->TryTriggerGag(RagdollGagData);
	}
}

void AHNKPlayerCharacter::OnRep_AnimationOverrides()
{
	BP_OnRep_AnimationOverrides();
}

void AHNKPlayerCharacter::TryInitPlayerCosmetics()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalPlayerController())
	{
		return;
	}
	
	if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld()))
	{
		if (UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>())
		{
			if (UHNKSaveGame_Player* PlayerSaveGame = Cast<UHNKSaveGame_Player>(SaveGameSubsystem->GetSaveGameInstance(EHNKSaveType::ST_Player)))
			{
				if (!PlayerSaveGame->PlayerCosmetics.IsValid())
				{
					SanitizePlayerCosmetics(PlayerSaveGame->PlayerCosmetics);
				}
				
				Server_SetPlayerCosmetics(PlayerSaveGame->PlayerCosmetics);
			}
		}
	}
}

void AHNKPlayerCharacter::Server_SetPlayerCosmetics_Implementation(const FHNKPlayerCosmeticsData& InPlayerCosmetics)
{
	SetPlayerCosmetics(InPlayerCosmetics);
}

void AHNKPlayerCharacter::SetPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics)
{
	PlayerCosmetics = InPlayerCosmetics;
	OnRep_PlayerCosmetics();
}

void AHNKPlayerCharacter::OnRep_PlayerCosmetics()
{
	ApplyPlayerCosmetics(PlayerCosmetics);
}

void AHNKPlayerCharacter::ApplyPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics)
{
	BP_ApplyPlayerCosmetics(InPlayerCosmetics);
}

void AHNKPlayerCharacter::SanitizePlayerCosmetics(FHNKPlayerCosmeticsData& InOutPlayerCosmetics) const
{
	if (!InOutPlayerCosmetics.BodyType.IsValid())
	{
		InOutPlayerCosmetics.BodyType = DefaultPlayerCosmetics.BodyType;
	}
	
	if (!InOutPlayerCosmetics.HairType.IsValid())
	{
		InOutPlayerCosmetics.HairType = DefaultPlayerCosmetics.HairType;
	}
	
	if (!InOutPlayerCosmetics.HairColor.IsValid())
	{
		InOutPlayerCosmetics.HairColor = DefaultPlayerCosmetics.HairColor;
	}

	if (!InOutPlayerCosmetics.EyesType.IsValid())
	{
		InOutPlayerCosmetics.EyesType = DefaultPlayerCosmetics.EyesType;
	}
	
	if (!InOutPlayerCosmetics.EyeColor.IsValid())
	{
		InOutPlayerCosmetics.EyeColor = DefaultPlayerCosmetics.EyeColor;
	}
	
	if (!InOutPlayerCosmetics.MouthType.IsValid())
	{
		InOutPlayerCosmetics.MouthType = DefaultPlayerCosmetics.MouthType;
	}
}
