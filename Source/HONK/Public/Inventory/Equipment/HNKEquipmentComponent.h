// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "Components/ActorComponent.h"

// HONK Includes
#include "HNKEquipmentComponent.generated.h"

class UHNKEquipmentInstance;
class UHNKItemInstance;
struct FGameplayTagContainer;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class HONK_API UHNKEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHNKEquipmentComponent();
	
	//~Begin UObject
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~End UObject

	void EquipItem(UHNKItemInstance* ItemInstance);
	
	void UnequipItem(UHNKEquipmentInstance* EquipmentInstance);
	
	UFUNCTION(BlueprintPure)
	UHNKEquipmentInstance* FindEquipmentByItemInstance(UHNKItemInstance* ItemInstance);
	
	UFUNCTION(BlueprintPure)
	UHNKEquipmentInstance* FindEquipmentInSlot(const FGameplayTag& SlotTag);
	
	void SetEquipmentAttachmentVisibility(const FGameplayTag& SlotTag, bool bVisibility);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SetEquipmentAttachmentVisibility(const FGameplayTag& SlotTag, bool bVisibility);
	
protected:
	UPROPERTY(Replicated)
	TArray<TObjectPtr<UHNKEquipmentInstance>> EquippedItems;
};
