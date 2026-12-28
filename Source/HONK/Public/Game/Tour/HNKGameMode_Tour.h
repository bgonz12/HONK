// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "GameplayTagContainer.h"
#include "Game/HNKGameMode.h"
#include "Inventory/HNKInventoryTypes.h"
#include "Save/HNKSaveableObjectInterface.h"

#include "HNKGameMode_Tour.generated.h"

class AHNKItemDrop;
class USaveGame;

UCLASS()
class HONK_API AHNKGameMode_Tour : public AHNKGameMode, public IHNKSaveableObjectInterface
{
	GENERATED_BODY()
	
public:
	//~Begin IHNKSaveableObjectInterface
	virtual void SaveObject(USaveGame* SaveGame) override;
	virtual void LoadObject(USaveGame* SaveGame) override;
	//~End IHNKSaveableObjectInterface
	
	UFUNCTION(BlueprintCallable)
	void SaveGame();
	
	UFUNCTION(BlueprintCallable)
	void LoadGame();
	
	UFUNCTION(BlueprintCallable)
	void UnlockItem(TSubclassOf<UHNKItemDefinition> InItemDef);
	
	UFUNCTION(BlueprintCallable)
	void UpdatePlacedItemTransform(const FGuid& Guid, const FTransform& InTransform);
	
protected:
	// Need to pull this from somewhere. Maybe the game instance?
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	FGameplayTag CurrentLevelTag;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (EditCondition=bOverrideUnlockedItems))
	TArray<TSubclassOf<UHNKItemDefinition>> UnlockedItems;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bOverrideUnlockedItems = false;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	TMap<FGuid, FHNKPlacedItemData> PlacedItems;
};
