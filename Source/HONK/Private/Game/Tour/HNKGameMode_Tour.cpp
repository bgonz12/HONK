// Fill out your copyright notice in the Description page of Project Settings.

#include "Game/Tour/HNKGameMode_Tour.h"

// HONK Includes
#include "Game/Tour/HNKGameState_Tour.h"
#include "Inventory/Item/HNKItemDefinition.h"
#include "Inventory/Item/HNKItemDrop.h"
#include "Save/HNKSaveGameSubsystem.h"
#include "Save/HNKSaveGame_Tour.h"

// Engine Includes
#include "Kismet/GameplayStatics.h"

void AHNKGameMode_Tour::SaveObject(USaveGame* SaveGame)
{
	if (!SaveGame)
	{
		return;
	}
	
	if (UHNKSaveGame_Tour* SessionSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		if (!bOverrideUnlockedItems)
		{
			SessionSave->UnlockedItems = UnlockedItems;
		}
		
		for (TPair<FGuid, FHNKPlacedItemData> PlacedItem : PlacedItems)
		{
			const FGuid& Key = PlacedItem.Key;
			const FHNKPlacedItemData& Value = PlacedItem.Value;
			
			if (!Key.IsValid())
			{
				return;
			}
			
			FHNKTourLevelSaveData& LevelData = SessionSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
			
			FHNKPlacedItemSaveData& SaveData = LevelData.PlacedItems.FindOrAdd(Key);
			SaveData.ItemDef = Value.ItemDef;
			SaveData.PlacedTransform = Value.PlacedTransform;
		}
	}
	
	if (AHNKGameState_Tour* TourGameState = Cast<AHNKGameState_Tour>(GameState))
	{
		TourGameState->SaveObject(SaveGame);
	}
}

void AHNKGameMode_Tour::LoadObject(USaveGame* SaveGame)
{
	if (!SaveGame)
	{
		return;
	}
	
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	
	if (UHNKSaveGame_Tour* SessionSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		if (!bOverrideUnlockedItems)
		{
			UnlockedItems = SessionSave->UnlockedItems;
		}
		
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			
		FHNKTourLevelSaveData& LevelData = SessionSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
		for (TPair<FGuid, FHNKPlacedItemSaveData> PlacedItem : LevelData.PlacedItems)
		{
			const FGuid& Key = PlacedItem.Key;
			const FHNKPlacedItemSaveData& Data = PlacedItem.Value;
			
			TSubclassOf<UHNKItemDefinition> ItemDef = Data.ItemDef;
			if (!ItemDef)
			{
				continue;
			}
			
			UHNKItemDefinition* ItemDefCDO = ItemDef->GetDefaultObject<UHNKItemDefinition>();
			if (!ItemDefCDO)
			{
				continue;
			}
			
			TSubclassOf<AHNKItemDrop> ItemDropClass = ItemDefCDO->ItemDropClass;
			if (!ItemDropClass)
			{
				continue;
			}
			
			if (AHNKItemDrop* ItemDrop = World->SpawnActor<AHNKItemDrop>(ItemDropClass, Data.PlacedTransform, SpawnParams))
			{
				ItemDrop->SetGuid(Key);
				ItemDrop->SetActorTransform(Data.PlacedTransform);
				
				FHNKPlacedItemData& PlacedItemData = PlacedItems.FindOrAdd(Key);
				PlacedItemData.ItemDef = ItemDef;
				PlacedItemData.PlacedTransform = Data.PlacedTransform;
				PlacedItemData.ItemDrop = ItemDrop;
			}
		}
	}
	
	if (AHNKGameState_Tour* TourGameState = Cast<AHNKGameState_Tour>(GameState))
	{
		TourGameState->LoadObject(SaveGame);
	}
}


void AHNKGameMode_Tour::SaveGame()
{
	if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld()))
	{
		if (UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>())
		{
			SaveGameSubsystem->SaveObject(this);
			SaveGameSubsystem->TrySavingDataToDisk(EHNKSaveType::ST_Tour);
		}
	}
}

void AHNKGameMode_Tour::LoadGame()
{
	if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld()))
	{
		if (UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>())
		{
			SaveGameSubsystem->LoadObject(this);
		}
	}
}

void AHNKGameMode_Tour::UnlockItem(TSubclassOf<UHNKItemDefinition> InItemDef)
{
	if (!UnlockedItems.Contains(InItemDef))
	{
		UnlockedItems.Add(InItemDef);
	}	
}

void AHNKGameMode_Tour::UpdatePlacedItemTransform(const FGuid& Guid, const FTransform& InTransform)
{
	if (FHNKPlacedItemData* PlacedItemData = PlacedItems.Find(Guid))
	{
		PlacedItemData->PlacedTransform = InTransform;
	}
}
