// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Save/HNKSaveableObjectInterface.h"

#include "HNKGoalActor.generated.h"

UCLASS()
class HONK_API AHNKGoalActor : public AActor, public IHNKSaveableObjectInterface
{
	GENERATED_BODY()

public:
	AHNKGoalActor();

	//~Begin AActor
	virtual void BeginPlay() override;
	//~End AActor

	//~Begin IHNKSaveableObjectInterface
	virtual void SaveObject(USaveGame* SaveGame) override;
	virtual void LoadObject(USaveGame* SaveGame) override;
	//~End IHNKSaveableObjectInterface
	
	void InitializeGoal();
	
	void SetupGoal();
	UFUNCTION(BlueprintImplementableEvent)
	void BP_SetupGoal();
	
	void CleanupGoal();
	UFUNCTION(BlueprintImplementableEvent)
	void BP_CleanupGoal();
	
	UFUNCTION(BlueprintCallable)
	void CompleteGoal();
	
protected:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Goal")
	TObjectPtr<UBillboardComponent> BillboardComponent;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Goal")
	FGameplayTag LevelTag;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FGameplayTag GoalTag;
	
	UPROPERTY(Transient, BlueprintReadOnly, VisibleAnywhere, Category = "Goal")
	bool bGoalCompleted = false;
};
