// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"

// HONK Includes

#include "HNKGoalManager.generated.h"

class AHNKGoalActor;

UCLASS()
class HONK_API AHNKGoalManager : public AActor
{
	GENERATED_BODY()

public:
	AHNKGoalManager();

	//~Begin AActor
	virtual void BeginPlay() override;
	//~End AActor

	FGameplayTag GetLevelTag();
	
protected:
	void InitializeGoalActors();
	
protected:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Goal Manager")
	FGameplayTag LevelTag;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Goal Manager")
	TArray<AHNKGoalActor*> GoalActors;
};
