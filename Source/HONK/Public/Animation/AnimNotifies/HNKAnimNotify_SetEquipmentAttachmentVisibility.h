// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"

// HONK Includes
#include "GAS/HNKGameplayTags.h"

#include "HNKAnimNotify_SetEquipmentAttachmentVisibility.generated.h"

/**
 * 
 */
UCLASS()
class HONK_API UHNKAnimNotify_SetEquipmentAttachmentVisibility : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	//~Begin UAnimNotify
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	//~End UAnimNotify
	
protected:
	UPROPERTY(EditAnywhere)
	FGameplayTag EquipmentSlotTag = HNKGameplayTags::Equipment_Slot_MainHand;
	
	UPROPERTY(EditAnywhere)
	bool bVisibility = false;
};
