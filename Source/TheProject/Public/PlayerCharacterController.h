// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "PlayerCharacterController.generated.h"

class UCharacterMovementComponent;
class APlayerCharacter;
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
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupInputComponent() override;
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	bool CanWallJump(float CurrentTime, float TimeSinceWall);

	void Jump();
	bool DetectWall(FVector& OutWallNormal, APlayerCharacter* PlayerCharacter);
	void WallJump(const FVector& WallNormal);
	void OnJumpFinished();
	void WallRun();
	void UpdateWallHug();
	void EndWallHug(UCharacterMovementComponent* PlayerMovement);
	UFUNCTION()
	void EnableWallHugAgain();
	UFUNCTION()
	void DisableWallJump();
	UFUNCTION()
	void OnBeginInteract();
	UFUNCTION()
	void OnEndInteract();
	
	void Roll();
	
	void ToggleMenu();
	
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
	UPROPERTY(EditAnywhere)
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere)
	UInputAction* RollAction;
	UPROPERTY(EditAnywhere)
	UInputAction* InteractAction;
	UPROPERTY(EditAnywhere)
	UInputAction* ToggleMenuAction;
	
	UPROPERTY(EditAnywhere)
	float RollStrength = 2000.f;
	
	//WALLJUMP STUFF
	UPROPERTY(EditAnywhere)
	float WallCheckDistance = 120.f;
	UPROPERTY(EditAnywhere)
	float WallCheckInterval = 0.05f;
	UPROPERTY(EditAnywhere)
	float WallJumpStrength = 650.f;
	UPROPERTY(EditAnywhere)
	float WallJumpLeeway = 0.4f;
	UPROPERTY(EditAnywhere)
	float WallJumpCooldown = 0.75f;
	float LastWallJumpTime = 0.0f;
	float TimeSinceLastWallCheck = 0.0f;
	FVector LastValidWallNormal = FVector::ZeroVector;
	float LastWallDetectionTime = 0.0f;
	
	//WALLHUG STUFF
	UPROPERTY(EditAnywhere)
	float WallHugGravityScale = 0.12f;
	UPROPERTY(EditAnywhere)
	float WallHugMaxSlideSpeed = 380.f;
	
	bool bHasWallJumped = false;
	bool bIsWallHugging = false;
	bool bIsJumpKeyHeld = false;
	bool bCanStartWallHug = true;
	FTimerHandle WallHugDelayTimer;
	FTimerHandle WallJumpDelayTimer;
};
