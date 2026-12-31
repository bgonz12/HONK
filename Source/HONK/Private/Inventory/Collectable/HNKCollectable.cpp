// Fill out your copyright notice in the Description page of Project Settings.

#include "Inventory/Collectable/HNKCollectable.h"

// HONK Includes
#include "Player/HNKPlayerCharacter.h"

// Engine Includes
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Save/HNKSaveGameSubsystem.h"
#include "Save/HNKSaveGame_Tour.h"

AHNKCollectable::AHNKCollectable()
{
	SetReplicates(true);
	
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetSphereRadius(125.f);
	SphereComponent->SetRelativeLocation(FVector(0.f, 0.f, 125.f));
	SphereComponent->SetCollisionProfileName("OverlapAllDynamic");
	SphereComponent->SetupAttachment(RootComponent);
}

void AHNKCollectable::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
#if WITH_EDITOR
	SetGuid(GetActorGuid());
#endif // WITH_EDITOR
}

void AHNKCollectable::BeginPlay()
{
	Super::BeginPlay();
	
	if (HasAuthority())
	{
		SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AHNKCollectable::HandleSphereComponentBeginOverlap);
		
		if (bSavePersistent)
		{
			if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld()))
			{
				if (UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>())
				{
					SaveGameSubsystem->LoadObject(this);
					
					if (bCollected && bDestroyOnCollected)
					{
						Destroy();
					}
				}
			}
		}
	}
}

void AHNKCollectable::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HasAuthority())
	{
		SphereComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AHNKCollectable::HandleSphereComponentBeginOverlap);
		
		if (bSavePersistent)
		{
			if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(GetWorld()))
			{
				if (UHNKSaveGameSubsystem* SaveGameSubsystem = GameInstance->GetSubsystem<UHNKSaveGameSubsystem>())
				{
					SaveGameSubsystem->SaveObject(this);
				}
			}
		}
	}
	
	Super::EndPlay(EndPlayReason);
}

const FGuid& AHNKCollectable::GetGuid() const
{
	return Guid;
}

void AHNKCollectable::SetGuid(const FGuid& InGuid)
{
	Guid = InGuid;
}

void AHNKCollectable::SaveObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* TourSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = TourSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
	
		FHNKCollectableItemSaveData& CollectableSave = LevelData.CollectableItems.FindOrAdd(GetGuid());
		CollectableSave.bCollected = bCollected;
	}
}

void AHNKCollectable::LoadObject(USaveGame* SaveGame)
{
	if (UHNKSaveGame_Tour* TourSave = Cast<UHNKSaveGame_Tour>(SaveGame))
	{
		FHNKTourLevelSaveData& LevelData = TourSave->LevelData.FindOrAdd(GetWorld()->GetPrimaryAssetId());
	
		FHNKCollectableItemSaveData& CollectableSave = LevelData.CollectableItems.FindOrAdd(GetGuid());
		bCollected = CollectableSave.bCollected;
	}
}

void AHNKCollectable::HandleSphereComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TryCollect(OtherActor);
}

void AHNKCollectable::TryCollect(AActor* OtherActor)
{
	if (!CanCollect(OtherActor))
	{
		return;
	}
	
	Collect(OtherActor);
}

void AHNKCollectable::Collect(AActor* OtherActor)
{
	bCollected = true;
	
	BP_Collect(OtherActor);
	
	OnCollected.Broadcast(this, OtherActor);
	
	if (bDestroyOnCollected)
	{
		Destroy();
	}
}

bool AHNKCollectable::CanCollect(AActor* OtherActor)
{
	if (OtherActor->IsA(AHNKPlayerCharacter::StaticClass()))
	{
		return true;
	}
	
	return false;
}

