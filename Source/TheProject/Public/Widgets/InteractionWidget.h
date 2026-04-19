// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractionWidget.generated.h"

class UTextBlock;
class UProgressBar;
struct FInteractableData;
class APlayerCharacter;
/**
 * 
 */
UCLASS()
class THEPROJECT_API UInteractionWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere)
	APlayerCharacter* PlayerCharacter;
	
	void UpdateWidget(const FInteractableData* InteractableData) const;
	
protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UTextBlock* NameText;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UTextBlock* ActionText;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UTextBlock* QuantityText;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UTextBlock* KeyPressedText;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UProgressBar* InteractionProgressBar;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	float CurrentInteractionDuration;
	
	UFUNCTION()
	float UpdateInteractionProgress();
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
};
