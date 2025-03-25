// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryActorComponent.h"

// Sets default values
UInventoryActorComponent::UInventoryActorComponent()
{
 	// Set this actor to call Tick() every frame.
	PrimaryComponentTick.bCanEverTick = false;
	InventorySize = 12;

}

TArray<UItemObject*> UInventoryActorComponent::GetAllItems()
{
	return InventoryItems;
}

UItemObject* UInventoryActorComponent::GetItemAtIndex(int Index)
{
	if (Index >= InventoryItems.Num() || Index < 0 )
	{
		return nullptr;
	}
	return InventoryItems[Index];
}


bool UInventoryActorComponent::UseItemAtIndex(int Index, AA01_TankGamePlayerPawn* Pawn)
{
	if (Index >= InventoryItems.Num() || 0)
	{
		return false;
	}
	UItemObject* UsedItem = InventoryItems[Index];
	UsedItem->UseItem(Pawn);
	InventoryItems.RemoveAt(Index);
	return true;
}

bool UInventoryActorComponent::DeleteItemAtIndex(int Index)
{
	if (Index >= InventoryItems.Num() || Index < 0)
	{
		return false;
	}
	InventoryItems.RemoveAt(Index);
	return true;
}

bool UInventoryActorComponent::AddItem(UItemObject* NewItem)
{
	if (InventoryItems.Num() >= InventorySize)
		return false;
	InventoryItems.Add(NewItem);
	return true;
}

void UInventoryActorComponent::CreateDefaultItems()
{
	UItemObject* TempItem;
	
    TempItem = NewObject<UItemObject>();
    TempItem->SetName("Health");
    TempItem->SetDescription("A potion to recover lost health");
    InventoryItems.Add(TempItem);
	
    TempItem = NewObject<UItemObject>();
    TempItem->SetName("Speed");
    TempItem->SetDescription("Makes you faster for 10 seconds");
    InventoryItems.Add(TempItem);
    
    TempItem = NewObject<UItemObject>();
    TempItem->SetName("Shrink");
    TempItem->SetDescription("Makes you shrink for 10 seconds");
    InventoryItems.Add(TempItem);
	
    TempItem = NewObject<UItemObject>();
    TempItem->SetName("Freeze");
    TempItem->SetDescription("Makes you freeze time for 10 seconds");
    InventoryItems.Add(TempItem);
}

// Called when the game starts or when spawned
void UInventoryActorComponent::BeginPlay()
{
	Super::BeginPlay();
	CreateDefaultItems();
}

