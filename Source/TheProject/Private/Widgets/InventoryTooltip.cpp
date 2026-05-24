// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/InventoryTooltip.h"

#include "ItemBase.h"
#include "Components/TextBlock.h"
#include "Items/ItemDataStructs.h"
#include "Widgets/InventoryItemSlot.h"

void UInventoryTooltip::NativeConstruct()
{
	Super::NativeConstruct();
	
	const UItemBase* ItemBeingHovered = InventorySlotBeingHovered->GetItemReference();
	switch (ItemBeingHovered->ItemType)
	{
	case EItemType::EIT_Consumable:
		ItemType->SetText(FText::FromString("Consumable"));
		DamageValue->SetVisibility(ESlateVisibility::Collapsed);
		ArmorRating->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case EItemType::EIT_Armor:
		ItemType->SetText(FText::FromString("Armor"));
		DamageValue->SetVisibility(ESlateVisibility::Collapsed);
		StackSizeText->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case EItemType::EIT_Quest:
		ItemType->SetText(FText::FromString("Quest"));
		ArmorRating->SetVisibility(ESlateVisibility::Collapsed);
		StackSizeText->SetVisibility(ESlateVisibility::Collapsed);
		DamageValue->SetVisibility(ESlateVisibility::Collapsed);
		SellValue->SetVisibility(ESlateVisibility::Collapsed);
		StackWeight->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case EItemType::EIT_Scroll:
		ItemType->SetText(FText::FromString("Scroll"));
		ArmorRating->SetVisibility(ESlateVisibility::Collapsed);
		StackSizeText->SetVisibility(ESlateVisibility::Collapsed);
		DamageValue->SetVisibility(ESlateVisibility::Collapsed);
		SellValue->SetVisibility(ESlateVisibility::Collapsed);
		StackWeight->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case EItemType::EIT_Sellable:
		ItemType->SetText(FText::FromString("Sellable"));
		ArmorRating->SetVisibility(ESlateVisibility::Collapsed);
		DamageValue->SetVisibility(ESlateVisibility::Collapsed);
		break;
	case EItemType::EIT_Weapon:
		ItemType->SetText(FText::FromString("Weapon"));
		ArmorRating->SetVisibility(ESlateVisibility::Collapsed);
		StackSizeText->SetVisibility(ESlateVisibility::Collapsed);
		break;
	}
	
	ItemName->SetText(ItemBeingHovered->ItemTextData.Name);
	DamageValue->SetText(FText::AsNumber(ItemBeingHovered->ItemStatistics.DamageValue));
	ArmorRating->SetText(FText::AsNumber(ItemBeingHovered->ItemStatistics.ArmorValue));
	UsageText->SetText(ItemBeingHovered->ItemTextData.UsageText);
	ItemDescription->SetText(ItemBeingHovered->ItemTextData.Description);
	SellValue->SetText(FText::AsNumber(ItemBeingHovered->ItemStatistics.SellValue));
	
	const FString WeightInfo = {"Weight: " + FString::SanitizeFloat(ItemBeingHovered->GetItemStackWeight())};
	StackWeight->SetText(FText::FromString(WeightInfo));
	
	if (ItemBeingHovered->ItemNumericData.bIsStackable)
	{
		const FString StackInfo = {"Max stack size: " + FString::FromInt(ItemBeingHovered->ItemNumericData.MaxStackSize)};
		StackSizeText->SetText(FText::FromString(StackInfo));
	}
	else
	{
		StackSizeText->SetVisibility(ESlateVisibility::Collapsed);
	}
}
