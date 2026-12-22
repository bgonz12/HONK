// Fill out your copyright notice in the Description page of Project Settings.

#include "Game/HNKGameState.h"

#include "Goal/HNKGoalManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// HONK Includes

void AHNKGameState::Server_PlayerReadyUp_Implementation(APlayerController* PlayerController)
{
	if (!ReadyPlayerControllers.Contains(PlayerController))
	{
		ReadyPlayerControllers.AddUnique(PlayerController);
	}
}

void AHNKGameState::Server_PlayerUnreadyUp_Implementation(APlayerController* PlayerController)
{
	if (ReadyPlayerControllers.Contains(PlayerController))
	{
		ReadyPlayerControllers.Remove(PlayerController);
	}
}

void AHNKGameState::HandleMatchHasStarted()
{
	Super::HandleMatchHasStarted();
	
	AHNKGoalManager* GoalManager = Cast<AHNKGoalManager>(UGameplayStatics::GetActorOfClass(this, AHNKGoalManager::StaticClass()));
	if (!GoalManager)
	{
		return;
	}
	
	GoalManager->GetLevelTag();
}
