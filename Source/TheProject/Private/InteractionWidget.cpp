// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/InteractionWidget.h"

#include "InteractionInterface.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UInteractionWidget::UpdateWidget(const FInteractableData* InteractableData) const
{
	switch(InteractableData->InteractableType)
	{
	case EInteractableType::EIT_Pickup:
		KeyPressedText->SetText(FText::FromString("Press"));
		InteractionProgressBar->SetVisibility(ESlateVisibility::Collapsed);
		if (InteractableData->Quantity<2)
		{
			QuantityText->SetVisibility(ESlateVisibility::Collapsed);
		}
		else
		{
			QuantityText->SetText(FText::Format(NSLOCTEXT("InteractionWidget", "QuantityText", "x{0}"),
				InteractableData->Quantity));
			QuantityText->SetVisibility(ESlateVisibility::Visible);
		}
		break;
	case EInteractableType::EIT_Container:
		break;
	case EInteractableType::EIT_Door:
		break;
	case EInteractableType::EIT_Npc:
		break;
	case EInteractableType::EIT_Toggle:
		break;
	}
	
	ActionText->SetText(InteractableData->Action);
	NameText->SetText(InteractableData->Name);
}

float UInteractionWidget::UpdateInteractionProgress()
{
	return 0.0f;
}

void UInteractionWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	InteractionProgressBar->PercentDelegate.BindUFunction(this, "UpdateInteractionProgress");
}

void UInteractionWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	KeyPressedText->SetText(FText::FromString("Press"));
	CurrentInteractionDuration = 0.0f;
}
