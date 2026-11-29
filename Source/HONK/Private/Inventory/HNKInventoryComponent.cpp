// Fill out your copyright notice in the Description page of Project Settings.

#include "Inventory/HNKInventoryComponent.h"

// HONK Includes
#include "Inventory/HNKInventoryStatics.h"
#include "Inventory/ItemFragment/HNKItemFragment_Useable.h"
#include "Inventory/ItemFragment/HNKItemFragment_WorldRepresentation.h"
#include "Inventory/Item/HNKItemDefinition.h"
#include "Inventory/Item/HNKItemDrop.h"
#include "Inventory/Item/HNKItemInstance.h"

// Engine Includes
#include "MaterialPropertyHelpers.h"
#include "Inventory/Equipment/HNKEquipmentComponent.h"
#include "Inventory/Equipment/HNKEquipmentComponentInterface.h"
#include "Inventory/Equipment/HNKEquipmentInstance.h"
#include "Net/UnrealNetwork.h"

UHNKInventoryComponent::UHNKInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	SetIsReplicatedByDefault(true);
	
	// Allows UHNKItemInstance uobjects to be replicated
	bReplicateUsingRegisteredSubObjectList = true;
}

void UHNKInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(UHNKInventoryComponent, Items);
}

int32 UHNKInventoryComponent::AddItem(const FHNKItemDefinitionStack& InItemDefStack)
{
	AActor* MyOwner = GetOwner();
	if (!MyOwner || !MyOwner->HasAuthority())
	{
		return -1;
	}
	
	if (!IsValid(InItemDefStack.ItemDef))
	{
		return -1;
	}
	
	// Fill out existing ItemStacks with empty space
	const int32 MaxItemStackCount = UHNKInventoryStatics::GetMaxStackCount(InItemDefStack.ItemDef);
	if (MaxItemStackCount <= 0)
	{
		return -1;
	}
	
	int32 LastAddedItemIndex = -1;
	
	int32 RemainingCountToAdd = InItemDefStack.Count;
	while (RemainingCountToAdd > 0)
	{
		int32 ItemWithEmptySpaceIndex = FindStackWithEmptySpace(InItemDefStack.ItemDef);
		if (ItemWithEmptySpaceIndex >= 0)
		{
			const int32 CountToAdd = FMath::Min(MaxItemStackCount - Items[ItemWithEmptySpaceIndex].Count, RemainingCountToAdd);
	
			Items[ItemWithEmptySpaceIndex].Count += CountToAdd;
			RemainingCountToAdd -= CountToAdd;
			
			LastAddedItemIndex = ItemWithEmptySpaceIndex;
		}
		else
		{
			const int32 CountToAdd = FMath::Min(MaxItemStackCount, RemainingCountToAdd);
			
			UHNKItemInstance* ItemInstance = NewObject<UHNKItemInstance>(this);
			if (!ensure(ItemInstance))
			{
				return false;
			}
			
			AddReplicatedSubObject(ItemInstance);
			
			ItemInstance->Initialize(InItemDefStack.ItemDef);
			
			FHNKItemInstanceStack NewItemStack;
			NewItemStack.ItemInstance = ItemInstance;
			NewItemStack.Count = CountToAdd;
			RemainingCountToAdd -= CountToAdd;
			
			Items.Add(NewItemStack);
			
			OnInventoryItemAdded.Broadcast(this, ItemInstance);
			
			LastAddedItemIndex = Items.Num() - 1;
		}
	}
	
	OnRep_Items();
	return LastAddedItemIndex;
}

bool UHNKInventoryComponent::RemoveItem(UHNKItemInstance* ItemInstance, int32 Count)
{
	AActor* MyOwner = GetOwner();
	if (!MyOwner || !MyOwner->HasAuthority())
	{
		return false;
	}
	
	FHNKItemInstanceStack ItemStack;
	int32 ItemIndex = -1;
	if (!FindItemStackByInstance(ItemInstance, ItemStack, ItemIndex))
	{
		return false;
	}
	
	if (!Items.IsValidIndex(ItemIndex))
	{
		return false;
	}
	
	if (Count < 0 || Count >= Items[ItemIndex].Count)
	{
		Items.RemoveAt(ItemIndex);
		OnInventoryItemRemoved.Broadcast(this, ItemInstance);
		OnRep_Items();
	}
	else
	{
		Items[ItemIndex].Count -= Count;
	}
	
	return true;
}

void UHNKInventoryComponent::Server_DropItem_Implementation(UHNKItemInstance* ItemInstance)
{
	DropItem(ItemInstance);
}

bool UHNKInventoryComponent::DropItem(UHNKItemInstance* ItemInstance)
{
	AActor* MyOwner = GetOwner();
	if (!MyOwner || !MyOwner->HasAuthority())
	{
		return false;
	}
	
	FHNKItemInstanceStack ItemStack;
	int32 ItemIndex = -1;
	if (!FindItemStackByInstance(ItemInstance, ItemStack, ItemIndex))
	{
		return false;
	}
	
	if (!Items.IsValidIndex(ItemIndex))
	{
		return false;
	}
	
	const UHNKItemFragment_WorldRepresentation* Fragment = Cast<UHNKItemFragment_WorldRepresentation>(ItemInstance->FindFragmentByClass(UHNKItemFragment_WorldRepresentation::StaticClass()));
	if (!Fragment || !Fragment->bCanBeDropped || !Fragment->ItemDropClass)
	{
		return false;
	}
	
	if (UHNKEquipmentComponent* EquipmentComponent = UHNKInventoryStatics::GetEquipmentComponentFromActor(GetOwner()))
	{
		if (UHNKEquipmentInstance* EquipmentInstance = EquipmentComponent->FindEquipmentByItemInstance(ItemInstance))
		{
			EquipmentComponent->UnequipItem(EquipmentInstance);
		}
	}
	
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}
	
	FTransform DropTransform;
	if (!GetDropTransform(DropTransform))
	{
		return false;
	}
	
	AHNKItemDrop* ItemDrop = World->SpawnActor<AHNKItemDrop>(Fragment->ItemDropClass, DropTransform);
	
	FHNKItemDefinitionStack ItemDefStack;
	ItemDefStack.ItemDef = ItemInstance->ItemDef;
	ItemDefStack.Count = Items[ItemIndex].Count;
	ItemDrop->SetItemStack(ItemDefStack);

	RemoveItem(ItemInstance);
	return true;
}

void UHNKInventoryComponent::Server_UseItem_Implementation(UHNKItemInstance* ItemInstance)
{
	UseItem(ItemInstance);
}

bool UHNKInventoryComponent::UseItem(UHNKItemInstance* ItemInstance)
{
	AActor* MyOwner = GetOwner();
	if (!MyOwner || !MyOwner->HasAuthority())
	{
		return false;
	}
	
	if (!ItemInstance)
	{
		return false;
	}
	
	const UHNKItemFragment_Useable* Fragment = Cast<UHNKItemFragment_Useable>(ItemInstance->FindFragmentByClass(UHNKItemFragment_Useable::StaticClass()));
	if (!Fragment)
	{
		return false;
	}
	
	const bool bSuccess = Fragment->Use(GetOwner(), ItemInstance);
	
	if (bSuccess && Fragment->bConsumeOnUse)
	{
		RemoveItem(ItemInstance, 1);
	}
	
	return bSuccess;
}

bool UHNKInventoryComponent::FindItemInstance(TSubclassOf<UHNKItemDefinition> ItemDef, FHNKItemInstanceStack& ItemInstanceStack) const
{
	for (const FHNKItemInstanceStack& Stack : Items)
	{
		if (Stack.ItemInstance && Stack.ItemInstance->ItemDef == ItemDef)
		{
			ItemInstanceStack = Stack;
			return true;
		}
	}
	
	return false;
}

bool UHNKInventoryComponent::FindAllItemInstances(TSubclassOf<UHNKItemDefinition> ItemDef, TArray<FHNKItemInstanceStack>& ItemInstanceStacks) const
{
	bool bSuccess = false;
	
	for (const FHNKItemInstanceStack& Stack : Items)
	{
		if (Stack.ItemInstance && Stack.ItemInstance->ItemDef == ItemDef)
		{
			ItemInstanceStacks.Add(Stack);
			bSuccess = true;
		}
	}
	
	return bSuccess;
}

bool UHNKInventoryComponent::FindItemStackByInstance(UHNKItemInstance* ItemInstance, FHNKItemInstanceStack& OutItemStack, int32& OutItemIndex)
{
	for (int32 I = 0; I < Items.Num(); ++I)
	{
		const FHNKItemInstanceStack& Stack = Items[I];
		
		if (ItemInstance == Stack.ItemInstance)
		{
			OutItemStack = Stack;
			OutItemIndex = I;
			return true;
		}
	}
	
	return false;
}

void UHNKInventoryComponent::OnRep_Items()
{
	OnInventoryChanged.Broadcast(this);
}

int32 UHNKInventoryComponent::FindStackWithEmptySpace(TSubclassOf<UHNKItemDefinition> ItemDef) const
{
	if (!IsValid(ItemDef))
	{
		return -1;
	}
	
	const int32 MaxItemStackCount = UHNKInventoryStatics::GetMaxStackCount(ItemDef);
	if (MaxItemStackCount <= 1)
	{
		return -1;
	}
	
	for (int32 I = 0; I < Items.Num(); ++I)
	{
		const FHNKItemInstanceStack& ItemStack = Items[I];
		
		if (ItemStack.ItemInstance->ItemDef == ItemDef)
		{
			if (ItemStack.Count < MaxItemStackCount)
			{
				return I;
			}
		}
	}
	
	return -1;
}

bool UHNKInventoryComponent::GetDropTransform(FTransform& OutTransform) const
{
	AActor* MyOwner = GetOwner();
	if (!MyOwner)
	{
		return false;
	}
	
	OutTransform.SetLocation(MyOwner->GetActorLocation() + MyOwner->GetActorForwardVector() * 200.f);
	OutTransform.SetRotation(MyOwner->GetActorRotation().Quaternion());
	return true;
}

