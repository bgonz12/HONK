// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/Tour/HNKGameState_Tour.h"

// HONK Includes
#include "Game/Tour/HNKGameMode_Tour.h"

// Engine Includes
#include "Inventory/Item/HNKItemDefinition.h"
#include "Inventory/Item/HNKItemDrop.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetGuidLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Save/HNKSaveGame_Tour.h"

FAutoConsoleCommandWithWorldAndArgs CmdSetTimeRemaining(
	TEXT("hnk.GameState.TimeRemaining"), 
	TEXT(""),
	FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
	{
		AHNKGameState_Tour* TourGameState = Cast<AHNKGameState_Tour>(World->GetGameState());
		if (!TourGameState)
		{
			return;
		}
		
		if (Args.Num() > 0)
		{
			const float NewTimeRemaining = FCString::Atof(*Args[0]);
			TourGameState->SetTimeRemaining(NewTimeRemaining);
		}
	}), ECVF_Cheat);

FAutoConsoleCommandWithWorldAndArgs CmdSetCurrentMoney(
	TEXT("hnk.GameState.CurrentMoney"), 
	TEXT(""),
	FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
	{
		AHNKGameState_Tour* TourGameState = Cast<AHNKGameState_Tour>(World->GetGameState());
		if (!TourGameState)
		{
			return;
		}
		
		if (Args.Num() > 0)
		{
			const float NewTotalMoney = FCString::Atof(*Args[0]);
			TourGameState->SetCurrentMoney(NewTotalMoney);
		}
	}), ECVF_Cheat);

void AHNKGameState_Tour::SetTimeRemaining(float InTimeRemaining)
{
	TimeRemaining = InTimeRemaining;
}

void AHNKGameState_Tour::TryPurchaseItem(TSubclassOf<UHNKItemDefinition> ItemDef, const FTransform& Transform)
{
	if (!HasAuthority())
	{
		return;
	}
	
	if (!ItemDef)
	{
		return;
	}
	
	UHNKItemDefinition* ItemDefCDO = ItemDef->GetDefaultObject<UHNKItemDefinition>();
	if (!ItemDefCDO || !ItemDefCDO->ItemDropClass)
	{
		return;
	}
	
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	AHNKItemDrop* SpawnedItem = Cast<AHNKItemDrop>(World->SpawnActor(ItemDefCDO->ItemDropClass, &Transform, SpawnParams));
	if (!SpawnedItem)
	{
		return;
	}
	
	FGuid NewGuid = UKismetGuidLibrary::NewGuid();
	SpawnedItem->SetGuid(NewGuid);
	
	FHNKPlacedItemData PlacedItemData;
	PlacedItemData.ItemDef = ItemDef;
	PlacedItemData.PlacedTransform = Transform;
	PlacedItemData.ItemDrop = SpawnedItem;
	PlacedItems.Add(NewGuid, PlacedItemData);
}

void AHNKGameState_Tour::UpdatePlacedItemTransform(const FGuid& Guid, const FTransform& InTransform)
{
	if (FHNKPlacedItemData* PlacedItemData = PlacedItems.Find(Guid))
	{
		PlacedItemData->PlacedTransform = InTransform;
	}
}

void AHNKGameState_Tour::RefundAllPlacedItems()
{
	if (!HasAuthority())
	{
		return;
	}
	
	TArray<FGuid> PlacedItemKeys;
	PlacedItems.GetKeys(PlacedItemKeys);
	
	for (FGuid& Key : PlacedItemKeys)
	{
		if (FHNKPlacedItemData* PlacedItemData = PlacedItems.Find(Key))
		{
			if (PlacedItemData->ItemDrop)
			{
				PlacedItemData->ItemDrop->Destroy();
			}
		}
	}
	
	PlacedItems.Reset();
	SetCurrentMoney(TotalMoney);
}

void AHNKGameState_Tour::AddTotalMoney(int32 TotalMoneyToAdd)
{
	SetTotalMoney(TotalMoney + TotalMoneyToAdd);
}

void AHNKGameState_Tour::SetTotalMoney(int32 InTotalMoney)
{
	TotalMoney = InTotalMoney;
	OnRep_Money();
}

void AHNKGameState_Tour::SetCurrentMoney(int32 InCurrentMoney)
{
	CurrentMoney = InCurrentMoney;
	OnRep_Money();
}

void AHNKGameState_Tour::AddToTotalScore(int32 ScoreToAdd)
{
	TotalScore += ScoreToAdd;
	OnRep_TotalScore();
}

void AHNKGameState_Tour::OnRep_CurrentTourState()
{
	OnTourStateChanged.Broadcast(this, CurrentTourState);
}

void AHNKGameState_Tour::OnRep_Money()
{
	OnMoneyChanged.Broadcast(this);
}

void AHNKGameState_Tour::OnRep_TotalScore()
{
	OnTotalScoreChanged.Broadcast(this);
}

void AHNKGameState_Tour::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AHNKGameState_Tour, CurrentTourState);
	DOREPLIFETIME(AHNKGameState_Tour, TotalMoney);
	DOREPLIFETIME(AHNKGameState_Tour, CurrentMoney);
	DOREPLIFETIME(AHNKGameState_Tour, TotalScore);
}

void AHNKGameState_Tour::Server_PlayerReadyUp(APlayerController* PlayerController)
{
	Super::Server_PlayerReadyUp(PlayerController);
	
	if (AHNKGameMode* GameMode = Cast<AHNKGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		TArray<APlayerController*> PlayerControllers;
		GameMode->GetConnectedPlayerControllers(PlayerControllers);
			
		if (ReadyPlayerControllers.Num() >= PlayerControllers.Num())
		{
			SetCurrentTourState(EHNKTourState::TS_Performance); // Begin Performance
		}
	}
}

void AHNKGameState_Tour::Server_PlayerUnreadyUp(APlayerController* PlayerController)
{
	Super::Server_PlayerUnreadyUp(PlayerController);
}

void AHNKGameState_Tour::SaveObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* TourSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = TourSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
		
		// Save total money
		LevelData.TotalMoney = TotalMoney;
		
		// Save placed items
		for (TPair<FGuid, FHNKPlacedItemData> PlacedItem : PlacedItems)
		{
			const FGuid& Key = PlacedItem.Key;
			const FHNKPlacedItemData& Value = PlacedItem.Value;
			
			if (!Key.IsValid())
			{
				return;
			}
			
			FHNKPlacedItemSaveData& SaveData = LevelData.PlacedItems.FindOrAdd(Key);
			SaveData.ItemDef = Value.ItemDef;
			SaveData.PlacedTransform = Value.PlacedTransform;
		}
	}
}

void AHNKGameState_Tour::LoadObject(USaveGame* SaveGame)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	
	if (UHNKSaveGame_Tour* TourSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = TourSave->LevelData.FindOrAdd(World->GetPrimaryAssetId());
		
		// Load money
		TotalMoney = LevelData.TotalMoney;
		SetCurrentMoney(TotalMoney);
		
		// Load placed items
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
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
				
				SetCurrentMoney(TotalMoney - ItemDefCDO->BaseCost);
			}
		}
	}
}

void AHNKGameState_Tour::SetCurrentTourState(const EHNKTourState& InTourState)
{
	if (InTourState == CurrentTourState)
	{
		return;
	}
	
	EHNKTourState OldTourState = CurrentTourState;
	CurrentTourState = InTourState;
	
	BP_CurrentTourStateChanged(CurrentTourState);
	OnTourStateChanged.Broadcast(this, CurrentTourState);
}
