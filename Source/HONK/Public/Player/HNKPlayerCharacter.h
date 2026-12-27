// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// Engine Includes
#include "CoreMinimal.h"

// HONK Includes
#include "Character/HNKCharacter.h"
#include "Gameplay/Interaction/HNKInteractionSourceInterface.h"
#include "Inventory/Equipment/HNKEquipmentComponentInterface.h"
#include "Inventory/HNKInventoryInterface.h"
#include "Inventory/HNKInventoryTypes.h"
#include "Save/HNKSaveGame_Player.h"
#include "HNKPlayerCharacter.generated.h"

class UHNKProjectileFireComponent;
class UHNKEquipmentComponent;
class UHNKGagDataAsset;
class UHNKInteractionSourceComponent;
class UHNKInventoryComponent;
class UInputAction;
class UPhysicalAnimationComponent;

struct FHNKPlayerCosmeticsData;
struct FInputActionValue;

USTRUCT(BlueprintType)
struct FHNKAbilityInputBinding
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere, Category = BindInfo)
	FGameplayTag AbilityTag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	const UInputAction* InputAction = nullptr;
};

/**
 * Storing this in a struct to ensure clients receive all data when ragdoll state changes.
 */
USTRUCT(BlueprintType)
struct FHNKRagdollData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite)
	bool bIsInRagdoll = false;
	
	UPROPERTY(BlueprintReadWrite)
	FVector RagdollLaunchVelocity = FVector::ZeroVector;
};

UCLASS()
class HONK_API AHNKPlayerCharacter : public AHNKCharacter, public IHNKEquipmentComponentInterface, public IHNKInteractionSourceInterface, public IHNKInventoryInterface
{
	GENERATED_BODY()
	
public:
	AHNKPlayerCharacter(const FObjectInitializer& ObjectInitializer);
	
	//~Begin AActor
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~End AActor
	
	//~Begin APawn
	virtual void OnRep_Controller() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	//~End APawn

	//~Begin IHNKInteractionSourceInterface
	virtual UHNKInteractionSourceComponent* GetInteractionSourceComponent() const override;
	//~End IHNKInteractionSourceInterface
	
	//~Begin IHNKInventoryInterface
	virtual UHNKInventoryComponent* GetInventoryComponent() const override;
	//~End IHNKInventoryInterface

	//~Begin IHNKEquipmentComponentInterface
	virtual UHNKEquipmentComponent* GetEquipmentComponent() const override;
	//~End IHNKEquipmentComponentInterface
	
	virtual void SetAnimationOverrides(const FHNKAnimationOverrides& InAnimationOverrides);
	virtual void ClearAnimationOverrides();

	void LaunchRagdoll(const FVector& InRagdollLaunchVelocity);
	
	UHNKProjectileFireComponent* GetProjectileFireComponent() const { return ProjectileFireComponent; }
	
protected:
	//~Begin APawn
	virtual void PossessedBy(AController* NewController) override;
	//~End APawn	
	
	virtual bool CanMove();
	
	virtual bool CanJump();
	
	void Input_AbilityPressed(FGameplayTag AbilityTag);
	void Input_AbilityReleased(FGameplayTag AbilityTag);
	void Input_Move(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_JumpStarted(const FInputActionValue& Value);
	void Input_JumpReleased(const FInputActionValue& Value);
	void Input_Ragdoll(const FInputActionValue& Value);
	
	UFUNCTION(Server, Reliable)
	void Server_StartRagdoll(const FVector& InRagdollLaunchVelocity);
	void StartRagdoll(const FVector& InRagdollLaunchVelocity);
	
	UFUNCTION(Server, Reliable)
	void Server_TryStopRagdoll();
	void TryStopRagdoll();

	void StopRagdoll();

	UFUNCTION()
	void RagdollRecoverTimeEnd();
	
	UFUNCTION()
	void OnRep_RagdollProperties();
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void BP_RagdollPropertiesChanged();
	
	void TriggerRagdollGag();
	
	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnRep_AnimationOverrides();
	
	UFUNCTION()
	void OnRep_AnimationOverrides();
	
	virtual void TryInitPlayerCosmetics();
	
	UFUNCTION(Server, Reliable)
	virtual void Server_SetPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics);
	
	virtual void SetPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics);
	
	UFUNCTION()
	void OnRep_PlayerCosmetics();
	
	UFUNCTION(BlueprintCallable)
	virtual void ApplyPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics);
	UFUNCTION(BlueprintImplementableEvent)
	void BP_ApplyPlayerCosmetics(const FHNKPlayerCosmeticsData& InPlayerCosmetics);
	
	void SanitizePlayerCosmetics(FHNKPlayerCosmeticsData& InOutPlayerCosmetics) const;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> HairMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UPhysicalAnimationComponent> PhysicalAnimationComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UHNKInteractionSourceComponent> InteractionSourceComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UHNKInventoryComponent> InventoryComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UHNKEquipmentComponent> EquipmentComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UHNKProjectileFireComponent> ProjectileFireComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Input)
	TArray<FHNKAbilityInputBinding> AbilityInputBindings;
	
	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input)
	TObjectPtr<UInputAction> MoveInputAction;
   
	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input)
	TObjectPtr<UInputAction> LookInputAction;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input)
	TObjectPtr<UInputAction> JumpInputAction;
	
	/** Ragdoll Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Input)
	TObjectPtr<UInputAction> RagdollInputAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ragdoll")
	TSubclassOf<UGameplayEffect> RagdollStatusEffect;
	
	FActiveGameplayEffectHandle ActiveRagdollStatusEffect;
	
	UPROPERTY(ReplicatedUsing=OnRep_RagdollProperties, VisibleAnywhere, BlueprintReadWrite, Category = "Ragdoll")
	FHNKRagdollData RagdollData;
	
	UPROPERTY(Replicated, BlueprintReadWrite)
	bool bCanRecoverFromRagdoll = false;
	
	FTimerHandle RagdollRecoverTimerHandle;
	
	UPROPERTY(EditAnywhere, Category = "Ragdoll")
	TObjectPtr<UHNKGagDataAsset> RagdollGagData;
	
	UPROPERTY(ReplicatedUsing=OnRep_AnimationOverrides, Transient, VisibleAnywhere, BlueprintReadOnly)
	FHNKAnimationOverrides AnimationOverrides;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cosmetics")
	FHNKPlayerCosmeticsData DefaultPlayerCosmetics;
	
	UPROPERTY(ReplicatedUsing=OnRep_PlayerCosmetics, VisibleInstanceOnly, BlueprintReadOnly, Category = "Cosmetics")
	FHNKPlayerCosmeticsData PlayerCosmetics;
};
