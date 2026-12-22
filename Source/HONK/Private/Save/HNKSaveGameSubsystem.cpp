// Fill out your copyright notice in the Description page of Project Settings.


#include "Save/HNKSaveGameSubsystem.h"

// HONK Includes
#include "Save/HNKSaveableObjectInterface.h"
#include "Save/HNKSaveGame_Player.h"
#include "Save/HNKSaveGame_Tour.h"

// Engine Includes
#include "Kismet/GameplayStatics.h"

void UHNKSaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (!TryLoadingDataFromDisk(EHNKSaveType::ST_Player))
	{
		CreateNewSaveGame(EHNKSaveType::ST_Player);
	}
	
	if (!TryLoadingDataFromDisk(EHNKSaveType::ST_Tour))
	{
		CreateNewSaveGame(EHNKSaveType::ST_Tour);
	}
}

bool UHNKSaveGameSubsystem::TrySavingDataToDisk(EHNKSaveType SaveType)
{
	switch (SaveType)
	{
	case EHNKSaveType::ST_Player:
		if (PlayerSaveGameInstance)
		{
			return UGameplayStatics::SaveGameToSlot(PlayerSaveGameInstance, TEXT("PlayerSlot1"), 0);
		}
		break;
		
	case EHNKSaveType::ST_Tour:
		if (TourSaveGameInstance)
		{
			return UGameplayStatics::SaveGameToSlot(TourSaveGameInstance, TEXT("TourSlot1"), 0);
		}
		break;
		
	default:
		break;
	}
	
	return false;
}

bool UHNKSaveGameSubsystem::TryLoadingDataFromDisk(EHNKSaveType SaveType)
{
	switch (SaveType)
	{
	case EHNKSaveType::ST_Player:
		PlayerSaveGameInstance = Cast<UHNKSaveGame_Player>(UGameplayStatics::LoadGameFromSlot(TEXT("PlayerSlot1"), 0));
		return IsValid(PlayerSaveGameInstance);
		
	case EHNKSaveType::ST_Tour:
		TourSaveGameInstance = Cast<UHNKSaveGame_Tour>(UGameplayStatics::LoadGameFromSlot(TEXT("TourSlot1"), 0));
		return IsValid(TourSaveGameInstance);
		
	default:
		break;
	}
	
	return false;
}

void UHNKSaveGameSubsystem::CreateNewSaveGame(EHNKSaveType SaveType)
{
	switch (SaveType)
	{
	case EHNKSaveType::ST_Player:
		PlayerSaveGameInstance = Cast<UHNKSaveGame_Player>(UGameplayStatics::CreateSaveGameObject(UHNKSaveGame_Player::StaticClass()));
		break;
		
	case EHNKSaveType::ST_Tour:
		TourSaveGameInstance = Cast<UHNKSaveGame_Tour>(UGameplayStatics::CreateSaveGameObject(UHNKSaveGame_Tour::StaticClass()));
		break;
		
	default:
		break;
	}
}

UHNKSaveGame* UHNKSaveGameSubsystem::GetSaveGameInstance(EHNKSaveType SaveType) const
{
	switch (SaveType)
	{
	case EHNKSaveType::ST_Player:
		return PlayerSaveGameInstance;
		
	case EHNKSaveType::ST_Tour:
		return TourSaveGameInstance;
		
	default:
		break;
	}
	
	return nullptr;
}

void UHNKSaveGameSubsystem::SaveObject(UObject* Object)
{
	if (!TourSaveGameInstance)
	{
		return;
	}
	
	if (IHNKSaveableObjectInterface* SavableObject = Cast<IHNKSaveableObjectInterface>(Object))
	{
		SavableObject->SaveObject(TourSaveGameInstance);
	}
}

void UHNKSaveGameSubsystem::LoadObject(UObject* Object)
{
	if (!TourSaveGameInstance)
	{
		return;
	}
	
	if (IHNKSaveableObjectInterface* SavableObject = Cast<IHNKSaveableObjectInterface>(Object))
	{
		SavableObject->LoadObject(TourSaveGameInstance);
	}
}
