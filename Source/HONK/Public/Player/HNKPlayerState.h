#pragma once

// Engine Includes
#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"

// HONK Includes
#include "Gameplay/HNKDamageableInterface.h"

#include "HNKPlayerState.generated.h"

class UAbilitySystemComponent;
class UDataTable;
class UHNKGagDataAsset;

UCLASS()
class HONK_API AHNKPlayerState : public APlayerState, public IAbilitySystemInterface, public IHNKDamageableInterface
{
	GENERATED_BODY()
	
public:
	AHNKPlayerState();

	//~Begin IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~End IAbilitySystemInterface
	
	UFUNCTION(BlueprintCallable)
	void TryTriggerGag(UHNKGagDataAsset* GagData);

	UFUNCTION(BlueprintCallable)
	void EndCombo();
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_RefundAllPlacedItems();
	
protected:
	UFUNCTION(Server, Reliable)
	void Server_TryTriggerGag(UHNKGagDataAsset* GagData);
	
	void TriggerGag(UHNKGagDataAsset* GagData);
	
	UFUNCTION(BlueprintNativeEvent)
	void ScoreGag(UHNKGagDataAsset* GagData);
	
	UFUNCTION(BlueprintImplementableEvent)
	void BP_EndCombo();
	
protected:
	UPROPERTY()
	bool bAllowGags = true;;
};
