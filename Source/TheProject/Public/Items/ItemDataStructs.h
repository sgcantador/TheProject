#pragma once

#include  "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ItemDataStructs.generated.h"

UENUM()
enum class EItemQuality : uint8
{
	EIQ_Common UMETA(DisplayName = "Ceorlisc"),
	EIQ_Rare UMETA(DisplayName = "Sällsynt"),
	EIQ_Epic UMETA(DisplayName = "Epick"),
	EIQ_Mythic UMETA(DisplayName = "Mytomspunnen"),
	EIQ_Legendary UMETA(DisplayName = "Ætemest")
};

UENUM()
enum class EItemType : uint8
{
	EIT_Consumable UMETA(DisplayName = "Consumable"),
	EIT_Weapon UMETA(DisplayName = "Weapon"),
	EIT_Armor UMETA(DisplayName = "Armor"),
	EIT_Sellable UMETA(DisplayName = "Sellable"),
	EIT_Quest UMETA(DisplayName = "Quest"),
	EIT_Scroll UMETA(DisplayName = "Scroll")
};

USTRUCT()
struct FItemStatistics
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(EditAnywhere)
	float ArmorValue;
	UPROPERTY(EditAnywhere)
	float DamageValue;
	UPROPERTY(EditAnywhere)
	float AttackSpeed;
	UPROPERTY(EditAnywhere)
	float RestorationAmount;
	UPROPERTY(EditAnywhere)
	float SellValue;
	UPROPERTY(EditAnywhere)
	float LifeStealAmount;
	UPROPERTY(EditAnywhere)
	float LifeDrainAmount;
	UPROPERTY(EditAnywhere)
	float Luck;
};

USTRUCT()
struct FItemTextData
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
	UPROPERTY(EditAnywhere)
	FText InteractionText;
	UPROPERTY(EditAnywhere)
	FText UsageText;
};

USTRUCT()
struct FItemNumericData
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(EditAnywhere)
	float Weight;
	UPROPERTY(EditAnywhere)
	int32 MaxStackSize;
	UPROPERTY(EditAnywhere)
	bool bIsStackable;
};

USTRUCT()
struct FItemAssetData
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(EditAnywhere)
	UTexture2D* Icon;
	UPROPERTY(EditAnywhere)
	UStaticMesh* Mesh;
};

USTRUCT()
struct FItemData : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
	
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
};