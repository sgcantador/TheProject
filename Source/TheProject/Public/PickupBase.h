// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractionInterface.h"
#include "ItemBase.h"
#include "GameFramework/Actor.h"
#include "PickupBase.generated.h"

class UItemBase;

UCLASS()
class THEPROJECT_API APickupBase : public AActor, public IInteractionInterface
{
	GENERATED_BODY()
	
public:
	APickupBase();
	virtual void Tick(float DeltaTime) override;
	void InitializePickup(const TSubclassOf<UItemBase> BaseClass, const int32 InQuantity);
	void InitializeDrop(UItemBase* ItemToDrop, const int32 InQuantity);
	FORCEINLINE UItemBase* GetItemData(){return ItemReference;}
	virtual void BeginFocus() override;
	virtual void EndFocus() override;
	
protected:
	virtual void BeginPlay() override;
	virtual void Interact(APlayerCharacter* PlayerCharacter) override;
	void TakePickup(APlayerCharacter* Taker);
	void UpdateInteractableData();

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* PickupMesh;
	UPROPERTY(EditInstanceOnly)
	FDataTableRowHandle ItemRowHandle;
	UPROPERTY(VisibleAnywhere)
	UItemBase* ItemReference;
	UPROPERTY(EditInstanceOnly)
	int32 ItemQuantity;
	UPROPERTY(VisibleAnywhere)
	FInteractableData InstanceInteractableData;
	
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
