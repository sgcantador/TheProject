// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "InventoryComponent.h"
#include "PickupBase.h"
#include "Widgets/PlayerHUD.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	
	InteractionCheckFrequency = 0.1f;
	InteractionCheckDistance = 255.0f;
	
	PlayerInventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("PlayerInventory"));
	PlayerInventory->SetSlotsCapacity(PlayerSlotsCapacity);
	PlayerInventory->SetWeightCapacity(PlayerWeightCapacity);
}void APlayerCharacter::PerformInteractionCheck()
 {
 	InteractionData.LastInteractionCheckTime = GetWorld()->GetTimeSeconds();
	
 	FVector TraceStart { GetPawnViewLocation() };
 	FVector TraceEnd { TraceStart + (GetViewRotation().Vector() * InteractionCheckDistance) };
 	
 	DrawDebugLine(GetWorld(),TraceStart,TraceEnd,FColor::Red,false,1.0f, 0, 2.0f);
 	
 	FCollisionQueryParams QueryParams;
 	QueryParams.AddIgnoredActor(this);
 	FHitResult TraceHit;
 	
 	if (GetWorld()->LineTraceSingleByChannel(
 		TraceHit,
 		TraceStart,
 		TraceEnd,
 		ECC_Visibility,
 		QueryParams))
 	{
 		UE_LOG(LogTemp, Warning, TEXT("Trace Hit Actor: %s"), TraceHit.GetActor() ? *TraceHit.GetActor()->GetName() : TEXT("NULL"));
 		if (IsValid(TraceHit.GetActor()) && TraceHit.GetActor()->Implements<UInteractionInterface>())
 		{
 			const float Distance = (TraceStart - TraceHit.ImpactPoint).Size();
 			UE_LOG(LogTemp, Warning, TEXT("   -> Distance: %.1f | Valid for Interaction"), Distance);
 			if (TraceHit.GetActor() != InteractionData.CurrentInteractable && Distance <= InteractionCheckDistance)
 			{
 				UE_LOG(LogTemp, Warning, TEXT("→ Calling FoundInteractable()"));
 				FoundInteractable(TraceHit.GetActor());
 				return;
 			}
 			if (TraceHit.GetActor() == InteractionData.CurrentInteractable)
 			{
 				UE_LOG(LogTemp, Warning, TEXT("→ Skipped: Same actor or too far"));
 				return;
 			}
 		}
 	}
 	UE_LOG(LogTemp, Warning, TEXT("Trace Hit: Nothing"));
 	NoInteractableFound();
 }

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	HUD = Cast<APlayerHUD>(GetWorld()->GetFirstPlayerController()->GetHUD());
}



void APlayerCharacter::FoundInteractable(AActor* NewInteractable)
{
	if (IsInteracting()) {EndInteract();}
	
	if (InteractionData.CurrentInteractable)
	{
		TargetInteractable = InteractionData.CurrentInteractable;
		TargetInteractable->EndFocus();
	}
	InteractionData.CurrentInteractable = NewInteractable;
	TargetInteractable = NewInteractable;
	HUD->UpdateInteractionWidget(&TargetInteractable->InteractableData);
	TargetInteractable->BeginFocus();
}

void APlayerCharacter::NoInteractableFound()
{
	if (IsInteracting()) { GetWorldTimerManager().ClearTimer(InteractionTimer); }
	
	if (InteractionData.CurrentInteractable)
	{
		if (IsValid(TargetInteractable.GetObject()))
		{
			TargetInteractable->EndFocus();
		}
		HUD->HideInteractionWidget();
		InteractionData.CurrentInteractable = nullptr;
		TargetInteractable = nullptr;
	}
}

void APlayerCharacter::ToggleMenu()
{
	HUD->ToggleMenu();
}

void APlayerCharacter::DropItem(UItemBase* ItemToDrop, const int32 QuantityToDrop)
{
	if (PlayerInventory && PlayerInventory->FindMatchingItem(ItemToDrop))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.bNoFail = true;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		const FVector SpawnLocation{GetActorLocation() + (GetActorForwardVector()*50)};
		const FTransform SpawnTransform(GetActorRotation(), SpawnLocation);
		const int32 RemoveQuantity = PlayerInventory->RemoveAmountOfItem(ItemToDrop,QuantityToDrop);
		APickupBase* Pickup = GetWorld()->SpawnActor<APickupBase>(APickupBase::StaticClass(),SpawnTransform,SpawnParams);
		Pickup->InitializeDrop(ItemToDrop,RemoveQuantity);
	}
}

void APlayerCharacter::BeginInteract()
{
	PerformInteractionCheck();
	if (InteractionData.CurrentInteractable)
	{
		if (IsValid(TargetInteractable.GetObject()))
		{
			TargetInteractable->BeginInteract();
			if (FMath::IsNearlyZero(TargetInteractable->InteractableData.InteractionDuration, 0.1f))
			{
				TargetInteractable->Interact(this);
			}
			else
			{
				GetWorldTimerManager().SetTimer(
					InteractionTimer,
					this,
					&APlayerCharacter::Interact,
					TargetInteractable->InteractableData.InteractionDuration,
					false
					);
			}
		}
	}
}

void APlayerCharacter::EndInteract()
{
	GetWorldTimerManager().ClearTimer(InteractionTimer);
	
	if (IsValid(TargetInteractable.GetObject()))
	{
		TargetInteractable->EndInteract();
	}
}

void APlayerCharacter::Interact()
{
}

void APlayerCharacter::UpdateInteractionWidget()
{
	if (IsValid(TargetInteractable.GetObject()))
	{
		HUD->UpdateInteractionWidget(&TargetInteractable->InteractableData);
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (GetWorld()->TimeSince(InteractionData.LastInteractionCheckTime) > InteractionCheckFrequency)
	{
		PerformInteractionCheck();
	}
}

void APlayerCharacter::Jump()
{
	Super::Jump();
}


