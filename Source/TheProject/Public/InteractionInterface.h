// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractionInterface.generated.h"

class APlayerCharacter;

UENUM()
enum class EInteractableType : uint8
{
	EIT_Pickup UMETA(DisplayName = "Pickup"),
	EIT_Container UMETA(DisplayName = "Container"),
	EIT_Npc UMETA(DisplayName = "Npc"),
	EIT_Door UMETA(DisplayName = "Door"),
	EIT_Toggle UMETA(DisplayName = "Toggle")
};

USTRUCT()
struct FInteractableData
{
	GENERATED_USTRUCT_BODY()
	
	FInteractableData() : 
		InteractableType(EInteractableType::EIT_Pickup),
		Name(FText::GetEmpty()),
		Action(FText::GetEmpty()),
		Quantity(0),
		InteractionDuration(0.0f)
	{
		
	}
	
	UPROPERTY(EditInstanceOnly)
	EInteractableType InteractableType;
	UPROPERTY(EditInstanceOnly)
	FText Name;
	UPROPERTY(EditInstanceOnly)
	FText Action;
	UPROPERTY(EditInstanceOnly)
	int8 Quantity;
	UPROPERTY(EditInstanceOnly)
	float InteractionDuration;
};

UINTERFACE(MinimalAPI)
class UInteractionInterface : public UInterface
{
	GENERATED_BODY()
};


class THEPROJECT_API IInteractionInterface
{
	GENERATED_BODY()


public:
	UFUNCTION()
	virtual void BeginFocus();
	UFUNCTION()
	virtual void EndFocus();
	UFUNCTION()
	virtual void BeginInteract();
	UFUNCTION()
	virtual void EndInteract();
	UFUNCTION()
	virtual void Interact(APlayerCharacter* PlayerCharacter);
	FInteractableData InteractableData;
};
