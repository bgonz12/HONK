// Fill out your copyright notice in the Description page of Project Settings.

#include "GAS/Abilities/HNKGameplayAbilitySet.h"

// HONK Includes
#include "Gameplay/HNKGameplayStatics.h"

// Engine Includes
#include "AbilitySystemComponent.h"

void UHNKGameplayAbilitySet::GiveAbilities(UAbilitySystemComponent* AbilitySystemComponent, TArray<FGameplayAbilitySpecHandle>& OutAbilitySpecHandles) const
{
	for (const FHNKAbilityTagBinding& BindInfo : Abilities)
	{
		if (BindInfo.GameplayAbilityClass)
		{
			const int32 InputID = UHNKGameplayStatics::AbilityTagToInputID(BindInfo.AbilityTag);
			
			FGameplayAbilitySpecHandle AbilitySPecHandle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(BindInfo.GameplayAbilityClass, 1, InputID));
			OutAbilitySpecHandles.Add(AbilitySPecHandle);
		}
	}
}

void UHNKGameplayAbilitySet::ClearAbilities(UAbilitySystemComponent* AbilitySystemComponent) const
{
	for (const FHNKAbilityTagBinding& BindInfo : Abilities)
	{
		if (BindInfo.GameplayAbilityClass)
		{
			const int32 InputID = UHNKGameplayStatics::AbilityTagToInputID(BindInfo.AbilityTag);
			AbilitySystemComponent->ClearAllAbilitiesWithInputID(InputID);
		}
	}
}

void UHNKGameplayAbilitySet::ClearAbilitiesWithSpecHandles(UAbilitySystemComponent* AbilitySystemComponent, const TArray<FGameplayAbilitySpecHandle>& InAbilitySpecHandles) const
{
	for (const FGameplayAbilitySpecHandle& AbilitySpecHandle : InAbilitySpecHandles)
	{
		AbilitySystemComponent->ClearAbility(AbilitySpecHandle);
	}
}
