// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacterController.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/SPIRV-Headers/include/spirv/unified1/spirv.h>

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"

void APlayerCharacterController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn());
	if (!PlayerCharacter) return;
	
	TimeSinceLastWallCheck += DeltaSeconds;
	
	//Can we look fo walljump??
	if (PlayerCharacter->GetMovementComponent()->IsFalling() && TimeSinceLastWallCheck >= WallCheckInterval)
	{
		FVector WallNormal = FVector::ZeroVector;
		if (DetectWall(WallNormal, PlayerCharacter))
		{
			LastValidWallNormal = WallNormal;
			LastWallDetectionTime = GetWorld()->GetTimeSeconds();
		}
		
		TimeSinceLastWallCheck = 0.f;
	}
	//If we aren't falling anymore reset validWallNormal
	else if (!PlayerCharacter->GetMovementComponent()->IsFalling())
	{
		LastValidWallNormal = FVector::ZeroVector;
	}
	
	UpdateWallHug();
}

void APlayerCharacterController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered, this, &APlayerCharacterController::Move);
		EnhancedInputComponent->BindAction(LookAction,ETriggerEvent::Triggered, this, &APlayerCharacterController::Look);
		EnhancedInputComponent->BindAction(JumpAction,ETriggerEvent::Started, this, &APlayerCharacterController::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started,   this, &APlayerCharacterController::OnJumpStarted);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacterController::OnJumpFinished);
		EnhancedInputComponent->BindAction(RollAction,ETriggerEvent::Started, this, &APlayerCharacterController::Roll);
	}
}

void APlayerCharacterController::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	
	if (APawn* ControlledPawn = GetPawn())
	{
		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void APlayerCharacterController::Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddControllerYawInput(LookVector.X);
		ControlledPawn->AddControllerPitchInput(LookVector.Y);
	}
}

void APlayerCharacterController::Jump()
{
	if (APlayerCharacter* ControlledPawn = Cast<APlayerCharacter>(GetPawn()))
	{
		const float CurrentTime = GetWorld()->GetTimeSeconds();
		
		if (CurrentTime-LastWallJumpTime < WallJumpCooldown)
		{
			if (!ControlledPawn->GetMovementComponent()->IsFalling())
				ControlledPawn->Jump();
			return;
		}
		
		const float TimeSinceWall = GetWorld()->GetTimeSeconds() - LastWallDetectionTime;

		//We can wallJump if Time is close to leeway & We have a wall
		if (TimeSinceWall < WallJumpLeeway && !LastValidWallNormal.IsNearlyZero())
		{
			WallJump(LastValidWallNormal);
			LastValidWallNormal = FVector::ZeroVector;
			LastWallJumpTime = CurrentTime;
			return;                                   
		}
		ControlledPawn->Jump();
	}
	
}

void APlayerCharacterController::WallJump(const FVector& WallNormal)
{
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn());
	if (!PlayerCharacter || WallNormal.IsNearlyZero()) return;
	
	FVector JumpDirection = (WallNormal + FVector::UpVector * 1.15f).GetSafeNormal();
	
	FVector LaunchVelocity = JumpDirection * WallJumpStrength;
	LaunchVelocity.Z = WallJumpStrength;
	
	FVector CurrentVelocity = PlayerCharacter->GetVelocity();
	//we dismiss the velocity going towards the wall
	FVector Parallel = CurrentVelocity - FVector::DotProduct(CurrentVelocity,WallNormal) * WallNormal;
	//we give back 50% of the velocity towards wall
	LaunchVelocity += Parallel * 0.55f;
	
	PlayerCharacter->LaunchCharacter(LaunchVelocity,false,true);
}

void APlayerCharacterController::OnJumpStarted()
{
	bIsJumpKeyHeld = true;
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn());
	if (!PlayerCharacter) return;
	
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	const float TimeSinceWall = CurrentTime - LastWallDetectionTime;
	
	if (TimeSinceWall < WallJumpLeeway && !LastValidWallNormal.IsNearlyZero())
	{
		WallJump(LastValidWallNormal);
		LastValidWallNormal = FVector::ZeroVector;
		LastWallJumpTime = CurrentTime;
		
		bCanStartWallHug = false;
		GetWorldTimerManager().SetTimer(WallHugDelayTimer,this,&APlayerCharacterController::EnableWallHugAgain,0.35f, false);
		return;
	}
	
	WallRun();
}

void APlayerCharacterController::OnJumpFinished()
{
	bIsJumpKeyHeld = false;
}

void APlayerCharacterController::WallRun()
{
	if (!bCanStartWallHug) return;
	
	UE_LOG(LogTemp, Warning, TEXT("=== WALLRUN CALL ==="));
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn());
	if (!PlayerCharacter) return;
	
	UCharacterMovementComponent* PlayerMovement = Cast<UCharacterMovementComponent>(PlayerCharacter->GetMovementComponent());
	if (!PlayerMovement || !PlayerMovement->IsFalling()) return;
	
	FVector WallNormal;
	if (DetectWall(WallNormal,PlayerCharacter))
	{
		if (!bIsWallHugging)
		{
			bIsWallHugging = true;
			PlayerMovement->GravityScale = WallHugGravityScale;
			PlayerMovement->AirControl = 0.0f;
			UE_LOG(LogTemp, Warning, TEXT("=== WALL HUG STARTED ==="));
			
			FVector Vel = PlayerCharacter->GetVelocity();
			Vel.Z = FMath::Min(Vel.Z, 0.0f);
			PlayerMovement->Velocity = Vel;
		}
		
		LastValidWallNormal = WallNormal;
		
		FVector PushToWall = LastValidWallNormal * -380.f;
		PlayerCharacter->LaunchCharacter(PushToWall,false,false);
	}
	else if (bIsWallHugging)
		EndWallHug(PlayerMovement);
}

void APlayerCharacterController::UpdateWallHug()
{
	if (!bCanStartWallHug) return;
	
	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn());
	if (!PlayerCharacter) return;

	UCharacterMovementComponent* PlayerMovement = Cast<UCharacterMovementComponent>(PlayerCharacter->GetMovementComponent());
	if (!PlayerMovement || !bIsWallHugging) return;
	
	if (!bIsJumpKeyHeld)
	{
		EndWallHug(PlayerMovement);
		return;
	}
	
	//No wall
	FVector WallNormal;
	if (!DetectWall(WallNormal, PlayerCharacter))
	{
		EndWallHug(PlayerMovement);
		UE_LOG(LogTemp, Warning, TEXT("=== NO WALL ==="));
		return;
	}
	
	LastValidWallNormal = WallNormal;
	UE_LOG(LogTemp, Warning, TEXT("=== UPDATE FINISHED ==="));
	
	//We clamp max speed down
	FVector CurrentVelocity = PlayerCharacter->GetVelocity();
	
	
	// 1. Strong continuous push INTO the wall (this is what makes it stick)
	FVector StickForce = LastValidWallNormal * -650.f;
	PlayerCharacter->LaunchCharacter(StickForce, false, false);

	// 2. Force slow downward slide (this is what you want for now and for future wall-run)
	float DesiredDownSpeed = -180.0f;   // ← tweak this (negative = down)

	if (CurrentVelocity.Z > DesiredDownSpeed + 20.0f)
	{
		CurrentVelocity.Z = DesiredDownSpeed;
	}
	else if (CurrentVelocity.Z < -WallHugMaxSlideSpeed)
	{
		CurrentVelocity.Z = -WallHugMaxSlideSpeed;
	}

	// 3. Remove any velocity going AWAY from the wall
	float AwayComponent = FVector::DotProduct(CurrentVelocity, LastValidWallNormal);
	if (AwayComponent > 0.0f)
	{
		CurrentVelocity -= LastValidWallNormal * AwayComponent * 0.95f;
	}

	PlayerMovement->Velocity = CurrentVelocity;
}

void APlayerCharacterController::EndWallHug(UCharacterMovementComponent* PlayerMovement)
{
	if (!bIsWallHugging) return;
	
	bIsWallHugging = false;
	PlayerMovement->GravityScale = 1.f;
	PlayerMovement->AirControl = 0.8f;
	LastValidWallNormal = FVector::ZeroVector;
	UE_LOG(LogTemp, Warning, TEXT("=== WALL HUG ENDED ==="));
}

void APlayerCharacterController::EnableWallHugAgain()
{
	bCanStartWallHug = true;
}

void APlayerCharacterController::Roll()
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetPawn()))
	{
		FVector Direction = PlayerCharacter->GetMovementComponent()->GetPendingInputVector().GetSafeNormal();
		FVector LaunchVelocity = Direction * RollStrength;
		LaunchVelocity.Z = 0.f;
		// if (Direction.IsNearlyZero())
		// {
		// 	FVector BackDirection = (PlayerCharacter->GetActorForwardVector().GetSafeNormal())*(-1);
		// 	FVector BackLaunch = BackDirection * RollStrength/2;
		// 	BackLaunch.Z = 0.f;
		// 	PlayerCharacter->LaunchCharacter(BackLaunch, true, true);
		// }
		// else
		// {
			PlayerCharacter->LaunchCharacter(LaunchVelocity,false,false);
		// }
	}
}

bool APlayerCharacterController::DetectWall(FVector& OutWallNormal, APlayerCharacter* PlayerCharacter)
{
	if (!PlayerCharacter || !PlayerCharacter->GetMovementComponent()->IsFalling()) return false;
	
	UCapsuleComponent* Capsule = PlayerCharacter->GetCapsuleComponent();
	if (!Capsule) return false;
	
	const float CapsuleRadious = Capsule->GetScaledCapsuleRadius();
	const float CapsuleHalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	
	const FVector PlayerLocation = PlayerCharacter->GetActorLocation();
	const FVector PlayerVelocity = PlayerCharacter->GetVelocity();
	
	TArray<FVector> SweepDirections;
	for (int32 i = 0; i<8; ++i)
	{
		float Angle = i*45.0f*(3.141593f/180.f);
		FVector Direction = FVector(FMath::Cos(Angle),FMath::Sin(Angle),0.0f);
		SweepDirections.Add(Direction.GetSafeNormal());
	}
	
	FHitResult Hit;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(PlayerCharacter);
	CollisionParams.bTraceComplex = false;
	
	for (const FVector& Direction : SweepDirections)
	{
		const FVector Start = PlayerLocation;
		const FVector End = Start + Direction * WallCheckDistance;
		
		FCollisionShape CapsuleShape = FCollisionShape::MakeCapsule(CapsuleRadious, CapsuleHalfHeight);
		
		bool bHit = GetWorld()->SweepSingleByChannel(
			Hit,
			Start,
			End,
			FQuat::Identity,
			ECollisionChannel::ECC_WorldStatic,
			CapsuleShape,
			CollisionParams
			);
		
		if (bHit)
		{
			const FVector Normal = Hit.ImpactNormal.GetSafeNormal();
			//Is it wall?
			if (FMath::Abs(Normal.Z) > 0.35f)
			{
				continue;
			}
			OutWallNormal = Normal;
			FVector DebugCenter = PlayerLocation + Direction * (WallCheckDistance * 0.5f);
			DrawDebugCapsule(GetWorld(), DebugCenter, CapsuleHalfHeight, CapsuleRadious, 
							 FQuat::Identity, FColor::Yellow, false, 0.08f);

			DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 18.f, 12, FColor::Green, false, 0.8f);
			DrawDebugDirectionalArrow(GetWorld(), Hit.ImpactPoint, 
									  Hit.ImpactPoint + Normal * 120.f, 
									  25.f, FColor::Cyan, false, 0.8f);
			return true;
		}
	}
	return false;
}

void APlayerCharacterController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			Subsystem->ClearAllMappings();
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void APlayerCharacterController::OnUnPossess()
{
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			Subsystem->ClearAllMappings();
		}
	}
	
	Super::OnUnPossess();
}
