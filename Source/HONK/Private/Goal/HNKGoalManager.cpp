// Fill out your copyright notice in the Description page of Project Settings.


#include "Goal/HNKGoalManager.h"

// HONK Includes
#include "Goal/HNKGoalActor.h"
#include "Save/HNKSaveGameSubsystem.h"

// Engine Includes
#include "Kismet/GameplayStatics.h"


AHNKGoalManager::AHNKGoalManager()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SetReplicates(true);
}

void AHNKGoalManager::BeginPlay()
{
	Super::BeginPlay();
	
	InitializeGoalActors();
}

FGameplayTag AHNKGoalManager::GetLevelTag()
{
	return LevelTag;
}

void AHNKGoalManager::InitializeGoalActors()
{
	if (!HasAuthority())
	{
		return;
	}
	
	UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld());
	if (!GameInstance)
	{
		return;
	}
	
	UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>();
	if (!SaveGameSubsystem)
	{
		return;
	}
	
	for (AHNKGoalActor* GoalActor : GoalActors)
	{
		if (!GoalActor)
		{
			continue;
		}
		
		SaveGameSubsystem->LoadObject(GoalActor);
		
		GoalActor->InitializeGoal();
	}
}

