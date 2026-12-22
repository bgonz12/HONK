// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "GameplayTagContainer.h"
#include "Engine/DeveloperSettings.h"

#include "HNKTourDeveloperSettings.generated.h"

USTRUCT(BlueprintType)
struct FHNKTourGoalDefinition
{
	GENERATED_USTRUCT_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FGameplayTag GoalTag;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FText DisplayName;
};

USTRUCT(BlueprintType)
struct FHNKTourLevelDefinition
{
	GENERATED_USTRUCT_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FGameplayTag LevelTag;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FText DisplayName;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FHNKTourGoalDefinition> Goals;
};

/**
 *
 */
UCLASS(Config=Game, defaultconfig, meta = (DisplayName="HONK Tour Settings"))
class HONK_API UHNKTourDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	//UFUNCTION(BlueprintCallable)
	//bool GetTourLevelDefinition(const FGameplayTag& LevelTag,  FHNKTourLevelDefinition& OutLevel);
	
public:
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Tour Settings")
	TArray<FHNKTourLevelDefinition> TourLevels; 
};
