// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/Equipment/HNKEquipmentAttachment.h"

AHNKEquipmentAttachment::AHNKEquipmentAttachment()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHNKEquipmentAttachment::GetProjectileSpawnTransform(FTransform& OutTransform)
{
	OutTransform = GetActorTransform();
}

void AHNKEquipmentAttachment::SetEquipmentAttachmentVisibility(bool bNewVisibility)
{
	BP_SetAttachmentVisibility(bNewVisibility);
}

