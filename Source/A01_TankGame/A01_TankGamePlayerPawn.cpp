// Fill out your copyright notice in the Description page of Project Settings.


#include "A01_TankGamePlayerPawn.h"

// Sets default values
AA01_TankGamePlayerPawn::AA01_TankGamePlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

}

// Called when the game starts or when spawned
void AA01_TankGamePlayerPawn::BeginPlay()
{
	Super::BeginPlay();

	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		if (InventoryWidgetClass)
		{
			InventoryWidget = CreateWidget<UInventoryWidget>(PlayerController, InventoryWidgetClass);
			InventoryWidget->AddToViewport();
			InventoryWidget->Owner = this; 
		}

		CreateDefaultItems();
	}
}

// Called every frame
void AA01_TankGamePlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AA01_TankGamePlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

UItemObject* AA01_TankGamePlayerPawn::GetItemAtIndex(int32 Index)
{
	if (Index >= InventoryItems.Num() || Index < 0)
	{
		return nullptr;
	}
	return InventoryItems[Index];
}

void AA01_TankGamePlayerPawn::DeleteItemAtIndex(int32 Index)
{
	if (Index >= InventoryItems.Num() || Index < 0)
	{
		return;
	}
	InventoryItems.RemoveAt(Index);
	InventoryWidget->RefreshInventory(InventoryItems);
}

void AA01_TankGamePlayerPawn::CreateDefaultItems()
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

	InventoryWidget->RefreshInventory(InventoryItems);
}
