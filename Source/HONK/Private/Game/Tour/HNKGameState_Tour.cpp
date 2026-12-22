// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/Tour/HNKGameState_Tour.h"

// HONK Includes
#include "Game/Tour/HNKGameMode_Tour.h"

// Engine Includes
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Save/HNKSaveGame_Tour.h"

void AHNKGameState_Tour::SetTimeRemaining(float InTimeRemaining)
{
	TimeRemaining = InTimeRemaining;
}

void AHNKGameState_Tour::OnRep_CurrentTourState()
{
	OnTourStateChanged.Broadcast(this, CurrentTourState);
}

void AHNKGameState_Tour::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AHNKGameState_Tour, CurrentTourState);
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
	if (UHNKSaveGame_Tour* SessionSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		SessionSave->TotalMoney = TotalMoney;
	}
}

void AHNKGameState_Tour::LoadObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* SessionSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		TotalMoney = SessionSave->TotalMoney;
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
