// HONK Includes
#include "Player/HNKPlayerState.h"
#include "Gameplay/HNKGagDataAsset.h"

// Engine Includes
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

AHNKPlayerState::AHNKPlayerState()
{
	SetNetUpdateFrequency(10.f);
}

UAbilitySystemComponent* AHNKPlayerState::GetAbilitySystemComponent() const
{
	if (APawn* MyPawn = GetPawn())
	{
		return UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(MyPawn);
	}
	
	return nullptr;
}

void AHNKPlayerState::TryTriggerGag(UHNKGagDataAsset* GagData)
{
	// Redundant checks here to avoid sending an RPC when we don't need to 
	if (!bAllowGags)
	{
		return;
	}
	
	Server_TryTriggerGag(GagData);
}

void AHNKPlayerState::Server_TryTriggerGag_Implementation(UHNKGagDataAsset* GagData)
{
	if (!bAllowGags)
	{
		return;
	}
	
	TriggerGag(GagData);
}

void AHNKPlayerState::TriggerGag(UHNKGagDataAsset* GagData)
{
	ScoreGag(GagData);
}

void AHNKPlayerState::ScoreGag_Implementation(UHNKGagDataAsset* GagData)
{
}

void AHNKPlayerState::EndCombo()
{
	BP_EndCombo();
}