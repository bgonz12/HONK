#pragma once

// Engine Includes
#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerController.h"

// HONK Includes
#include "HNKPlayerController.generated.h"

class UInputMappingContext;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHNKPlayerDependenciesReady, const AHNKPlayerController*, HNKPlayerController);

UENUM(BlueprintType)
enum class EHNKInputMappingContextMode : uint8
{
	IMCM_None UMETA(DisplayName="None"),
	IMCM_Default UMETA(DisplayName = "Default"),
	IMCM_BuildMode UMETA(DisplayName = "Build Mode")
};

USTRUCT(BlueprintType)
struct FHNKInputMappingContextSet
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	TArray<TObjectPtr<UInputMappingContext>> Contexts;
};

UCLASS()
class HONK_API AHNKPlayerController : public APlayerController, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	//~Begin AController
	virtual void InitPlayerState() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void OnRep_Pawn() override;
	virtual void OnRep_PlayerState() override;
	//~End AController
	
	//~Begin APlayerController
	virtual void BeginPlayingState() override;
	//~End APlayerController
	
	//~Begin IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~End IAbilitySystemInterface
	
	UFUNCTION(BlueprintImplementableEvent, Category = "HNKPlayerController")
	void BP_BeginPlayingState();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "HNKPlayerController")
	void BP_HandlePlayerDependenciesReady();
	
	UFUNCTION(BlueprintPure)
	bool ArePlayerDependenciesReady();
	
	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "HNKPlayerController|Pawn")
	void Server_ReadyUp();
	
	UFUNCTION(BlueprintCallable)
	void SetInputContextMode(EHNKInputMappingContextMode InInputContextMode);
	
protected:
	virtual void TryHandlePlayerDependenciesReady();
	
	virtual void HandlePlayerDependenciesReady();
	
public:
	UPROPERTY(BlueprintAssignable)
	FHNKPlayerDependenciesReady OnPlayerDependenciesReady;
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TMap<EHNKInputMappingContextMode, FHNKInputMappingContextSet> InputMappingContexts;
	
	EHNKInputMappingContextMode CurrentInputMappingContextMode = EHNKInputMappingContextMode::IMCM_None;
	
	bool bPlayerDependenciesReady = false;
};
