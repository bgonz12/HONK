// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "Components/ActorComponent.h"

// HONK Includes
#include "HNKInventoryComponent.generated.h"

class UHNKItemDefinition;
class UHNKItemInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHNKOnInventoryChanged, UHNKInventoryComponent*, InventoryComponent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHNKOnInventoryItemAdded, UHNKInventoryComponent*, InventoryComponent, UHNKItemInstance*, ItemInstance);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHNKOnInventoryItemRemoved, UHNKInventoryComponent*, InventoryComponent, UHNKItemInstance*, ItemInstance);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class HONK_API UHNKInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHNKInventoryComponent();
	
	//~Begin UObject
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~End UObject
	
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	int32 AddItem(const FHNKItemDefinitionStack& InItemDefStack);
	
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool RemoveItem(UHNKItemInstance* ItemInstance, int32 Count = -1);
	
	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Interaction")
	void Server_DropItem(UHNKItemInstance* ItemInstance);
	
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool DropItem(UHNKItemInstance* ItemInstance);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Interaction")
	void Server_UseItem(UHNKItemInstance* ItemInstance);
	
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool UseItem(UHNKItemInstance* ItemInstance);
	
	UFUNCTION(BlueprintCallable, Category = "Helper Functions")
	bool FindItemInstance(TSubclassOf<UHNKItemDefinition> ItemDef, FHNKItemInstanceStack& ItemInstanceStack) const;
	
	UFUNCTION(BlueprintCallable, Category = "Helper Functions")
	bool FindAllItemInstances(TSubclassOf<UHNKItemDefinition> ItemDef, TArray<FHNKItemInstanceStack>& ItemInstanceStacks) const;
	
	UFUNCTION(BlueprintCallable, Category = "Helper Functions")
	bool FindItemStackByInstance(UHNKItemInstance* ItemInstance, FHNKItemInstanceStack& OutItemStack, int32& OutItemIndex);
	
protected:
	UFUNCTION()
	void OnRep_Items();
	
	int32 FindStackWithEmptySpace(TSubclassOf<UHNKItemDefinition> ItemDef) const;

	bool GetDropTransform(FTransform& OutTransform) const;
	
protected:
	/** Fired when an Items array has changed. Fired on both server and clients after OnRep. */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FHNKOnInventoryChanged OnInventoryChanged;
	
	/** Fired when an Item Instance is added to the inventory. Only fired on the server. */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FHNKOnInventoryItemAdded OnInventoryItemAdded;

	/** Fired when an Item Instance is removed from the inventory. Only fired on the server. */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FHNKOnInventoryItemRemoved OnInventoryItemRemoved;
	
	UPROPERTY(ReplicatedUsing=OnRep_Items, VisibleInstanceOnly, BlueprintReadWrite)
	TArray<FHNKItemInstanceStack> Items;
};
