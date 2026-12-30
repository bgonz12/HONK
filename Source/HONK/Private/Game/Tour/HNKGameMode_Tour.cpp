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
