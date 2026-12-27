
#pragma once

#include "CoreMinimal.h"

// Engine Includes
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"

// HONK Includes
#include "Gameplay/HNKDamageableInterface.h"

#include "HNKCharacter.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;
class UHNKGameplayAbilitySet;
class UHNKHealthAttributeSet;
class UInputComponent;

UCLASS()
class HONK_API AHNKCharacter : public ACharacter, public IAbilitySystemInterface, public IHNKDamageableInterface, public IGameplayCueInterface
{
	GENERATED_BODY()

public:
	AHNKCharacter(const FObjectInitializer& ObjectInitializer);

	//~Begin AActor
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End AActor
	
	//~Begin APawn
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;
	//~End APawn
	
	//~Begin ACharacter
	virtual void LaunchCharacter(FVector LaunchVelocity, bool bXYOverride, bool bZOverride) override;
	virtual void Landed(const FHitResult& Hit) override;
	//~End ACharacter
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** IAbilitySystemInterface */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual void InitializeAbilitySystem();
	virtual void InitializeAttributes();
	virtual void InitializeAbilities();

	bool GetWasLaunched() const { return bWasLaunched; }
	
	UFUNCTION()
	void GameplayCue_PlaySound(EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters);
	
protected:
	void HandleControllerReady();
	
	void AimingTagChanged(const FGameplayTag GameplayTag, int32 NewCount);
	
	UFUNCTION(BlueprintImplementableEvent)
	void BP_AimingChanged();
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	const UHNKHealthAttributeSet* HealthAttributeSet;
	
	// Default attributes for a character for initializing on spawn/respawn.
	// This is an instant GE that overrides the values for attributes that get reset on spawn/respawn.
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "HNKCharacterBase|Abilities")
	TSubclassOf<UGameplayEffect> DefaultAttributes;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HNKCharacterBase|Abilities")
	TObjectPtr<UHNKGameplayAbilitySet> DefaultAbilitySet;
	
	TArray<FGameplayAbilitySpecHandle> DefaultAbilitySpecHandles;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	EGameplayEffectReplicationMode AscReplicationMode = EGameplayEffectReplicationMode::Mixed;
	
	UPROPERTY()
	bool bWasLaunched = false;
	
	UPROPERTY(BlueprintReadOnly)	
	bool bIsAiming = false;
	
	FDelegateHandle AimingTagChangedDelegateHandle;
};
