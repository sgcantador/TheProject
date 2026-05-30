// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InteractionInterface.h"
#include "PlayerCharacter.generated.h"

class UItemBase;
class APlayerHUD;
class IInteractionInterface;
class USpringArmComponent;
class UCameraComponent;
class UInventoryComponent;

USTRUCT()
struct FInteractionData
{
	GENERATED_USTRUCT_BODY()
	
	FInteractionData() : CurrentInteractable(nullptr), LastInteractionCheckTime(0.0f)
	{}
	UPROPERTY()
	AActor* CurrentInteractable;
	UPROPERTY()
	float LastInteractionCheckTime;
};

UCLASS()
class THEPROJECT_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();
	virtual void Tick(float DeltaTime) override;
	
	virtual void Jump() override;
	FORCEINLINE bool IsInteracting() const {return GetWorldTimerManager().IsTimerActive(InteractionTimer);}
	FORCEINLINE UInventoryComponent* GetInventory() const { return PlayerInventory; }
	
	void DropItem(UItemBase* ItemToDrop, const int32 QuantityToDrop);
	
	UFUNCTION()
	void BeginInteract();
	UFUNCTION()
	void EndInteract();
	void Interact();
	void UpdateInteractionWidget();
	void ToggleMenu();

protected:
	UPROPERTY(VisibleAnywhere)
	TScriptInterface<IInteractionInterface> TargetInteractable;
	
	float InteractionCheckFrequency;
	float InteractionCheckDistance;
	FTimerHandle InteractionTimer;
	FInteractionData InteractionData;
	
	virtual void BeginPlay() override;
	void PerformInteractionCheck();
	void FoundInteractable (AActor* NewInteractable);
	void NoInteractableFound();
	
	
	UPROPERTY(VisibleAnywhere)
	UInventoryComponent* PlayerInventory;
	
private:
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;
	UPROPERTY()
	APlayerHUD* HUD;
	
	int32 PlayerSlotsCapacity = 30;
	float PlayerWeightCapacity = 50.0f;
};
