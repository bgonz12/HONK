// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "GAS/Abilities/HNKGameplayAbility.h"
#include "HNKGameplayAbility_FireProjectile.generated.h"

class AHNKProjectile;

enum EHNKFireProjectileState : uint8
{
	FPS_AwaitingDispatch,
	FPS_AwaitingTargetData,
	FPS_ProjectileFired
};

/**
 * 
 */
UCLASS()
class HONK_API UHNKGameplayAbility_FireProjectile : public UHNKGameplayAbility
{
	GENERATED_BODY()
	
public:
	UHNKGameplayAbility_FireProjectile();
	
protected:
	//~Begin UGameplayAbility
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~End UGameplayAbility
	
	UFUNCTION()
	void HandleMontageNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);
	
	UFUNCTION()
	void HandleMontageCompleted();
	
	UFUNCTION()
	void HandleMontageCancelledOrInterrupted();
	
	void DispatchTargetData();
	
	void GetSpawnTransform(const FVector& InAimLocation, FTransform& OutSpawnTransform) const;
	
	UFUNCTION()
	void TargetDataReady(const FGameplayAbilityTargetDataHandle& TargetDataHandle);
	
	UFUNCTION()
	void TargetDataCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle);
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> Montage;
	
	UPROPERTY(EditDefaultsOnly)
	FName FireNotifyName = FName("FireProjectile");
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AHNKProjectile> ProjectileClass;
	
	UPROPERTY(EditDefaultsOnly)
	float MaxRange = 1000.f;
	
	UPROPERTY(EditDefaultsOnly)
	bool bEnableAttachmentVisibilityOnEnd = true;
	
	bool bMontageCompleted = false;
	
	EHNKFireProjectileState FireProjectileState = EHNKFireProjectileState::FPS_AwaitingDispatch;
};
