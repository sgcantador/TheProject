// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "PlayerCharacterController.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class THEPROJECT_API APlayerCharacterController : public APlayerController
{

	GENERATED_BODY()

protected:
	/*
	*	FUNCTIONS	 
	*/
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	/*
	*	VARIABLES	 
	*/
	UPROPERTY(EditAnywhere)
	UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditAnywhere)
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere)
	UInputAction* LookAction;
};
