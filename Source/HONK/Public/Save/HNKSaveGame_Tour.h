// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "GameplayTagContainer.h"
#include "Save/HNKSaveGame.h"

#include "HNKSaveGame_Tour.generated.h"

class UHNKItemDefinition;

USTRUCT(BlueprintType)
struct FHNKTourGoalSaveData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bGoalCompleted = false;
};

USTRUCT(BlueprintType)
struct FHNKPlacedItemSaveData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UHNKItemDefinition> ItemDef;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FTransform PlacedTransform;
};


USTRUCT(BlueprintType)
struct FHNKCollectableItemSaveData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bCollected;
};

USTRUCT(BlueprintType)
struct FHNKTourLevelSaveData
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FGameplayTag, FHNKTourGoalSaveData> GoalData;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FGuid, FHNKPlacedItemSaveData> PlacedItems;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FGuid, FHNKCollectableItemSaveData> CollectableItems;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 TotalMoney = 0;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 SpentMoney = 0;
};

UCLASS()
class HONK_API UHNKSaveGame_Tour : public UHNKSaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FPrimaryAssetId, FHNKTourLevelSaveData> LevelData;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<UHNKItemDefinition>> UnlockedItems;
	
};
