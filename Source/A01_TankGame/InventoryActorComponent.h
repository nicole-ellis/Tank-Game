// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemObject.h"
#include "A01_TankGamePlayerPawn.h"
#include "InventoryActorComponent.generated.h"

UCLASS()
class A01_TANKGAME_API UInventoryActorComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	UInventoryActorComponent();

	// Return boolean to determine success
	TArray<UItemObject*> GetAllItems();
	UItemObject* GetItemAtIndex(int Index);
	bool UseItemAtIndex(int Index, AA01_TankGamePlayerPawn* Pawn);
	bool DeleteItemAtIndex(int Index);
	bool AddItem(UItemObject* NewItem);
	void CreateDefaultItems();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Declaring variables
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int InventorySize;
	UPROPERTY()
	TArray<UItemObject*> InventoryItems;
};

