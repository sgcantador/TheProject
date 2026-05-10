// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryItemSlot.generated.h"

class UImage;
class UBorder;
class UInventoryTooltip;
class UDragItemVisual;
class UItemBase;
class UTextBlock;
/**
 * 
 */
UCLASS()
class THEPROJECT_API UInventoryItemSlot : public UUserWidget
{
	
	GENERATED_BODY()

public:
	FORCEINLINE void SetItemReference(UItemBase* ItemIn) {ItemReference = ItemIn; }
	FORCEINLINE UItemBase* GetItemReference() const { return ItemReference; }
	
protected:
	/*
	 * FUNCTIONS
	 */
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
		UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
		UDragDropOperation* InOperation) override;
	
	/*
	 * VARIABLES
	 */
	UPROPERTY(VisibleAnywhere)
	UItemBase* ItemReference;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDragItemVisual> DragItemVisualClass;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UInventoryTooltip> TooltipClass;
	
	UPROPERTY(VisibleAnywhere, meta=(BindWidget))
	UBorder* ItemBorder;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget))
	UImage* ItemIcon;
	UPROPERTY(VisibleAnywhere, meta=(BindWidget))
	UTextBlock* ItemQuantity;
};
