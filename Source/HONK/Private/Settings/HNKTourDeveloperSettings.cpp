// Fill out your copyright notice in the Description page of Project Settings.


#include "Settings/HNKTourDeveloperSettings.h"

bool UHNKTourDeveloperSettings::GetTourLevelDefinition(const TSoftObjectPtr<UWorld> Level,  FHNKTourLevelDefinition& OutLevel)
{
	for (const FHNKTourLevelDefinition& TourLevelDefinition : TourLevels)
	{
		if (TourLevelDefinition.Level == Level)
		{
			OutLevel = TourLevelDefinition;
			return true;
		}
	}
	
	return false;
}
