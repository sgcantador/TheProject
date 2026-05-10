// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PlayerHUD.generated.h"

class UInteractionWidget;
class UMainMenu;
struct FInteractableData;
/**
 * 
 */
UCLASS()
class THEPROJECT_API APlayerHUD : public AHUD
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMainMenu> MainMenuClass;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UInteractionWidget> InteractionWidgetClass;
	bool bIsMenuVisible;
	
	APlayerHUD();
	void DisplayMenu();
	void HideMenu();
	void ToggleMenu();
	void ShowInteractionWidget();
	void HideInteractionWidget();
	void UpdateInteractionWidget(const FInteractableData* InteractableData) const;
	
protected:
	UPROPERTY()
	UMainMenu* MainMenuWidget;
	UPROPERTY()
	UInteractionWidget* InteractionWidget;
	
	virtual void BeginPlay() override;
};
