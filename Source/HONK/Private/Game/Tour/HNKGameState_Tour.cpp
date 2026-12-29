// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/Tour/HNKGameState_Tour.h"

// HONK Includes
#include "Game/Tour/HNKGameMode_Tour.h"

// Engine Includes
#include "Kismet/GameplayStatics.h"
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
		LevelData.TotalMoney = TotalMoney;
	}
}

void AHNKGameState_Tour::LoadObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* TourSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = TourSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
		TotalMoney = LevelData.TotalMoney;
		SetCurrentMoney(TotalMoney);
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
