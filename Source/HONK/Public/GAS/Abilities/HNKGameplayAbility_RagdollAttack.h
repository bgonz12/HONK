// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "HNKGameplayAbility.h"
#include "HNKGameplayAbility_RagdollAttack.generated.h"

class UGameplayEffect;
class UHNKGagDataAsset;

/**
 * 
 */
UCLASS()
class HONK_API UHNKGameplayAbility_RagdollAttack : public UHNKGameplayAbility
{
	GENERATED_BODY()
	
public:
	UHNKGameplayAbility_RagdollAttack();

protected:
	//~Begin UGameplayAbility
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	//virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~End UGameplayAbility
	
	void HandleRagdollTagChanged(const FGameplayTag GameplayTag, int32 NewCount);
	
	void StartSweeping();
	void StopSweeping();
	
	void TrySweepRagdoll();
	
	bool IsValidSweepHit(const FHitResult& HitResult);
	
	UFUNCTION()
	void HandleSweepHit(const FHitResult& HitResult);
	
protected:
	UPROPERTY(EditAnywhere)
	UHNKGagDataAsset* OwnerGagData;
	
	UPROPERTY(EditAnywhere)
	UHNKGagDataAsset* TargetGagData;
	
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UGameplayEffect>> HitEffects;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName SweepOriginSocketName = NAME_None;
	
	UPROPERTY(EditAnywhere)
	FVector SweepHalfExtent = FVector(50.0f, 50.0f, 50.0f);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float RagdollSweepInterval = 0.5f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float RequiredSpeedForSweep = 200.f;
	
	// Runtime Properties
	UPROPERTY()
	TArray<AActor*> IgnoreActors;
	
	FTransform CachedSweepTransform;
	
	FTimerHandle SweepingTimerHandle;
};
