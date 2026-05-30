// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragItemVisual.generated.h"

class UTextBlock;
class UImage;
class UBorder;
/**
 * 
 */
UCLASS()
class THEPROJECT_API UDragItemVisual : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta =(BindWidget))
	UBorder* ItemBorder;
	UPROPERTY(meta =(BindWidget))
	UImage* ItemIcon;
	UPROPERTY(meta =(BindWidget))
	UTextBlock* ItemQuantity;
};
