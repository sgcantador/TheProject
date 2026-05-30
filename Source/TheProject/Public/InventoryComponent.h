// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnInventoryUpdated);

UENUM(BlueprintType)
enum class EItemAddResult : uint8
{
	IAR_NoItemAdded UMETA(DisplayName = "NoItemAdded"),
	IAR_PartialAmountItemAdded UMETA(DisplayName = "PartialAmountItemAdded"),
	IAR_AllItemAdded UMETA(DisplayName = "AllItemAdded")
};

USTRUCT(BlueprintType)
struct FItemAddResult
{
	GENERATED_BODY()
	FItemAddResult() : ActualAmountAdded(0), OperationResult(EItemAddResult::IAR_NoItemAdded), ResultMessage(FText::GetEmpty())
	{};
	UPROPERTY(BlueprintReadOnly)
	int32 ActualAmountAdded;
	UPROPERTY(BlueprintReadOnly)
	EItemAddResult OperationResult;
	UPROPERTY(BlueprintReadOnly)
	FText ResultMessage;
	
	static FItemAddResult AddedNone(const FText& ErrorText)
	{
		FItemAddResult AddedNoneResult;
		AddedNoneResult.ActualAmountAdded = 0;
		AddedNoneResult.OperationResult = EItemAddResult::IAR_NoItemAdded;
		AddedNoneResult.ResultMessage = ErrorText;
		return AddedNoneResult;
	};
	
	static FItemAddResult AddedPartial(const int32 PartialAmountAdded, const FText& ErrorText)
	{
		FItemAddResult AddedNoneResult;
		AddedNoneResult.ActualAmountAdded = PartialAmountAdded;
		AddedNoneResult.OperationResult = EItemAddResult::IAR_PartialAmountItemAdded;
		AddedNoneResult.ResultMessage = ErrorText;
		return AddedNoneResult;
	};
	
	static FItemAddResult AddedAll(const int32 AmountAdded, const FText& Message)
	{
		FItemAddResult AddedNoneResult;
		AddedNoneResult.ActualAmountAdded = AmountAdded;
		AddedNoneResult.OperationResult = EItemAddResult::IAR_AllItemAdded;
		AddedNoneResult.ResultMessage = Message;
		return AddedNoneResult;
	};
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class THEPROJECT_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION()
	UItemBase* FindMatchingItem(UItemBase* ItemIn) const;
	UFUNCTION()
	UItemBase* FindNextItemByID(UItemBase* ItemIn) const;
	UFUNCTION()
	UItemBase* FindNextPartialStack(UItemBase* ItemIn) const;
	UFUNCTION()
	FItemAddResult HandleAddItem(UItemBase* InputItem);
	UFUNCTION()
	void RemoveSingleInstanceOfItem(UItemBase* ItemToRemove);
	UFUNCTION()
	int32 RemoveAmountOfItem(UItemBase* ItemIn, int32 DesiredAmountToRemove);
	UFUNCTION()
	void SplitExistingStack(UItemBase* ItemIn, const int32 AmountToSplit);
	UFUNCTION()
	FORCEINLINE int32 GetSlotsCapacity() {return InventorySlotsCapacity; }
	UFUNCTION()
	FORCEINLINE float GetWeightCapacity() {return InventoryWeightCapacity; }
	UFUNCTION()
	FORCEINLINE float GetInventoryTotalWeight() {return InventoryTotalWeight;}
	UFUNCTION()
	FORCEINLINE TArray<UItemBase*> GetInventoryContents() const {return InventoryContents;}
	
	UFUNCTION()
	FORCEINLINE void SetSlotsCapacity(const int32 NewSlotsCapacity) { InventorySlotsCapacity += NewSlotsCapacity; }
	UFUNCTION()
	FORCEINLINE void SetWeightCapacity(const float NewWeightCapacity) {InventoryWeightCapacity += NewWeightCapacity; }
	
	FOnInventoryUpdated OnInventoryUpdated;

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere)
	float InventoryTotalWeight;
	UPROPERTY(VisibleAnywhere)
	int32 InventorySlotsCapacity;
	UPROPERTY(VisibleAnywhere)
	float InventoryWeightCapacity;
	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UItemBase>> InventoryContents;
	
	FItemAddResult HandleNonStackableItems(UItemBase* InputItem, int32 RequestedAddAmount);
	int32 HandleStackableItems(UItemBase* ItemIn, int32 RequestedAddAmount);
	int32 CalculateWeightAddAmount (UItemBase* ItemIn, int32 RequestedAddAmount);
	int32 CalculateNumberForFullStack(UItemBase* StackableItem, int32 InitialRequestedAddAmount);
	void AddNewItem(UItemBase* Item, const int32 AmountToAdd);
};
