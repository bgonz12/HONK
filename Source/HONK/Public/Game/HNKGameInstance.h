// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedFriendsGameInstance.h"
#include "GameplayTagContainer.h"
#include "Engine/GameInstance.h"
#include "HNKGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class HONK_API UHNKGameInstance : public UAdvancedFriendsGameInstance
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	FGameplayTag CurrentLevelTag;
};
