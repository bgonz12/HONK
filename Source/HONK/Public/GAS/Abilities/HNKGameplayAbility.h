// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "Abilities/GameplayAbility.h"

// HONK Includes
#include "HNKGameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class HONK_API UHNKGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UHNKGameplayAbility();
	
	//~Begin UGameplayAbility
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	//~End UGameplayAbility

protected:
	UPROPERTY(EditDefaultsOnly, AdvancedDisplay, Category = "HNKGameplayAbility")
	bool bActivateWhenGranted = false;
};
