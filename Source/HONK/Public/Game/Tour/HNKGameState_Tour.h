// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// HONK Includes
#include "Game/HNKGameState.h"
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
	
	UFUNCTION(BlueprintCallable)
	void SetTimeRemaining(float InTimeRemaining);

	UFUNCTION()
	void OnRep_CurrentTourState();
	
public:
	UPROPERTY(BlueprintAssignable)
	FHNKTourStateChanged OnTourStateChanged;
	
protected:
	UPROPERTY(ReplicatedUsing = OnRep_CurrentTourState, BlueprintReadOnly, VisibleAnywhere)
	EHNKTourState CurrentTourState = EHNKTourState::TS_None;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float TimeRemaining = 0.f;
	
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnywhere)
	int32 TotalMoney = 0;
};
