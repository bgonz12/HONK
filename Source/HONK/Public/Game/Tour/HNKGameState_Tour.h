// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "Game/HNKGameState.h"
#include "Inventory/HNKInventoryTypes.h"
#include "Save/HNKSaveableObjectInterface.h"

#include "HNKGameState_Tour.generated.h"

class APlayerController;

UENUM(BlueprintType)
enum class EHNKTourState : uint8
{
	TS_None,
	TS_BuildMode,
	TS_Performance,
	TS_DaySummary,
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHNKGameStateEvent, AHNKGameState_Tour*, GameState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHNKTourStateChanged, AHNKGameState_Tour*, GameState, EHNKTourState, NewTourState);

UCLASS()
class HONK_API AHNKGameState_Tour : public AHNKGameState, public IHNKSaveableObjectInterface
{
	GENERATED_BODY()
	
public:
	//~Begin UObject
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty > &OutLifetimeProps) const override;
	//~End UObject

	//~Begin AHNKGameState
	virtual void Server_PlayerReadyUp(APlayerController* PlayerController) override;
	virtual void Server_PlayerUnreadyUp(APlayerController* PlayerController) override;
	//~End AHNKGameState
	
	//~Begin IHNKSaveableObjectInterface
	virtual void SaveObject(USaveGame* SaveGame) override;
	virtual void LoadObject(USaveGame* SaveGame) override;
	//~End IHNKSaveableObjectInterface
	
	void SetCurrentTourState(const EHNKTourState& InTourState);
	
	UFUNCTION(BlueprintImplementableEvent)
	void BP_CurrentTourStateChanged(const EHNKTourState& NewTourState);
	
	// Shop functions
	UFUNCTION(BlueprintCallable)
	void TryPurchaseItem(TSubclassOf<UHNKItemDefinition> ItemDef, const FTransform& Transform);
	
	UFUNCTION(BlueprintCallable)
	void UpdatePlacedItemTransform(const FGuid& Guid, const FTransform& InTransform);
	
	void RefundAllPlacedItems();
	
	UFUNCTION(BlueprintCallable)
	void AddTotalMoney(int32 TotalMoneyToAdd);
	
	UFUNCTION(BlueprintCallable)
	void SetTotalMoney(int32 InTotalMoney);
	
	UFUNCTION(BlueprintCallable)
	void SetCurrentMoney(int32 InCurrentMoney);
	
	// Time/Score functions
	UFUNCTION(BlueprintCallable)
	void SetTimeRemaining(float InTimeRemaining);

	UFUNCTION(BlueprintCallable)
	void AddToTotalScore(int32 ScoreToAdd);
	
protected:
	UFUNCTION()
	void OnRep_CurrentTourState();
	
	UFUNCTION()
	void OnRep_Money();
	
	UFUNCTION()
	void OnRep_TotalScore();
	
public:
	UPROPERTY(BlueprintAssignable)
	FHNKTourStateChanged OnTourStateChanged;
	
	UPROPERTY(BlueprintAssignable)
	FHNKGameStateEvent OnMoneyChanged;

	UPROPERTY(BlueprintAssignable)
	FHNKGameStateEvent OnTotalScoreChanged;

protected:
	UPROPERTY(ReplicatedUsing = OnRep_CurrentTourState, BlueprintReadOnly, VisibleAnywhere)
	EHNKTourState CurrentTourState = EHNKTourState::TS_None;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	TMap<FGuid, FHNKPlacedItemData> PlacedItems;
	
	UPROPERTY(ReplicatedUsing = OnRep_Money, BlueprintReadWrite, EditAnywhere)
	int32 TotalMoney = 0;
	
	UPROPERTY(ReplicatedUsing = OnRep_Money, BlueprintReadWrite, EditAnywhere)
	int32 CurrentMoney = 0;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float TimeRemaining = 0.f;
	
	UPROPERTY(ReplicatedUsing = OnRep_TotalScore, BlueprintReadWrite, EditAnywhere)
	int32 TotalScore = 0;
};
