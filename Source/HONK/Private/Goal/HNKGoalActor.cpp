// Fill out your copyright notice in the Description page of Project Settings.


#include "Goal/HNKGoalActor.h"

// HONK Includes
#include "Save/HNKSaveGame_Tour.h"
#include "Save/HNKSaveGameSubsystem.h"

// Engine Includes
#include "Components/BillboardComponent.h"
#include "Kismet/GameplayStatics.h"

AHNKGoalActor::AHNKGoalActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	BillboardComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("BillboardComponent"));
	SetRootComponent(BillboardComponent);
}

void AHNKGoalActor::BeginPlay()
{
	Super::BeginPlay();
}

void AHNKGoalActor::SaveObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* Tour = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = Tour->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
		FHNKTourGoalSaveData& GoalData = LevelData.GoalData.FindOrAdd(GoalTag);
		
		GoalData.bGoalCompleted = bGoalCompleted;
	}
}

void AHNKGoalActor::LoadObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* Tour = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		if (FHNKTourLevelSaveData* LevelData = Tour->LevelData.Find(GetWorld()->GetPrimaryAssetId()))
		{
			if (FHNKTourGoalSaveData* GoalData = LevelData->GoalData.Find(GoalTag))
			{
				bGoalCompleted = GoalData->bGoalCompleted;
			}
		}
	}
}

void AHNKGoalActor::InitializeGoal()
{
	if (bGoalCompleted)
	{
		CleanupGoal();
	}
	else
	{
		SetupGoal();
	}
}

void AHNKGoalActor::SetupGoal()
{
	BP_SetupGoal();
}

void AHNKGoalActor::CleanupGoal()
{
	BP_CleanupGoal();
}

void AHNKGoalActor::CompleteGoal()
{
	bGoalCompleted = true;
	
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

	SaveGameSubsystem->SaveObject(this);
	
	CleanupGoal();
}

