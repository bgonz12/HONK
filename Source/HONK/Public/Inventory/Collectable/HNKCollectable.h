// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "GameFramework/Actor.h"

// HONK Includes
#include "Interfaces/HNKGuidInterface.h"
#include "Save/HNKSaveableObjectInterface.h"

#include "HNKCollectable.generated.h"

class USceneComponent;
class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHNKCollectableCollected, AHNKCollectable*, Collectable, AActor*, OtherActor);

UCLASS()
class HONK_API AHNKCollectable : public AActor, public IHNKGuidInterface, public IHNKSaveableObjectInterface
{
	GENERATED_BODY()
	
public:	
	AHNKCollectable();

	//~Begin AActor
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End AActor
	
	//~Begin IHNKGuidInterface
	virtual const FGuid& GetGuid() const override;
	virtual void SetGuid(const FGuid& InGuid) override;
	//~End IHNKGuidInterface
	
	//~Begin IHNKSaveableObjectInterface
	virtual void SaveObject(USaveGame* SaveGame) override;
	virtual void LoadObject(USaveGame* SaveGame) override;
	//~End IHNKSaveableObjectInterface
	
protected:
	UFUNCTION()
	void HandleSphereComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	void TryCollect(AActor* OtherActor);
	
	void Collect(AActor* OtherActor);
	UFUNCTION(BlueprintImplementableEvent)
	void BP_Collect(AActor* OtherActor);
	
	virtual bool CanCollect(AActor* OtherActor);

public:
	UPROPERTY(BlueprintAssignable)
	FHNKCollectableCollected OnCollected;
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UPROPERTY(VisibleInstanceOnly)
	FGuid Guid;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bSavePersistent = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bDestroyOnCollected = true;
	
	bool bCollected = false;
};
