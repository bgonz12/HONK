// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "Game/HNKGameMode.h"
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
	
protected:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (EditCondition=bOverrideUnlockedItems))
	TArray<TSubclassOf<UHNKItemDefinition>> UnlockedItems;
};
