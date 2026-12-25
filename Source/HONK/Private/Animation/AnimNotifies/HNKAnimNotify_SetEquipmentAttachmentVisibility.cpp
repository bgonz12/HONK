// Fill out your copyright notice in the Description page of Project Settings.

#include "Animation/AnimNotifies/HNKAnimNotify_SetEquipmentAttachmentVisibility.h"

// HONK Includes
#include "Character/HNKCharacter.h"
#include "Inventory/HNKInventoryStatics.h"
#include "Inventory/Equipment/HNKEquipmentComponent.h"

void UHNKAnimNotify_SetEquipmentAttachmentVisibility::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp)
	{
		return;
	}
	
	AHNKCharacter* OwnerCharacter = Cast<AHNKCharacter>(MeshComp->GetOwner());
	if (!OwnerCharacter)
	{
		return;
	}
	
	if (UHNKEquipmentComponent* EquipmentComponent = UHNKInventoryStatics::GetEquipmentComponentFromActor(OwnerCharacter))
	{
		EquipmentComponent->SetEquipmentAttachmentVisibility(HNKGameplayTags::Equipment_Slot_MainHand, bVisibility);
	}
}
