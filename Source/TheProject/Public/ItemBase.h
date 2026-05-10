// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Items/ItemDataStructs.h"
#include "ItemBase.generated.h"

class APlayerCharacter; 
class UInventoryComponent;

UCLASS()
class THEPROJECT_API UItemBase : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	FName ID;
	UPROPERTY(EditAnywhere)
	EItemType ItemType;
	UPROPERTY(EditAnywhere)
	EItemQuality ItemQuality;
	UPROPERTY(EditAnywhere)
	FItemStatistics ItemStatistics;
	UPROPERTY(EditAnywhere)
	FItemTextData ItemTextData;
	UPROPERTY(EditAnywhere)
	FItemNumericData ItemNumericData;
	UPROPERTY(EditAnywhere)
	FItemAssetData ItemAssetData;
	UPROPERTY(VisibleAnywhere, meta=(UIMin = 1, UIMax = 100))
	int32 Quantity;
	
	UPROPERTY()
	UInventoryComponent* OwningInventory;
	
	bool bIsCopy;
	bool bIsPickup;
	void ResetItemFlags();
	
	UItemBase();
	UFUNCTION()
	UItemBase* CreateItemCopy();
	
	UFUNCTION()
	FORCEINLINE float GetItemStackWeight() const { return Quantity * ItemNumericData.Weight; }
	UFUNCTION()
	FORCEINLINE float GetItemSingleWeight() const { return ItemNumericData.Weight; }
	UFUNCTION()
	FORCEINLINE bool IsFullStack() const { return Quantity == ItemNumericData.MaxStackSize; }
	UFUNCTION()
	void SetQuantity(const int32 NewQuantity);
	UFUNCTION()
	virtual void Use(APlayerCharacter* Player);
	
protected:
	bool operator == (const FName& OtherID) const
	{
		return ID == OtherID;
	}
};
