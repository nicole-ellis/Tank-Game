// Fill out your copyright notice in the Description page of Project Settings.


#include "HorizontalTankActor.h"

// Sets default values
AHorizontalTankActor::AHorizontalTankActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MovementDistance = 1000;
	MovementSpeed = 100;
	ToleranceThreshold = MovementSpeed/10;

	// Create a Root Component to attach everything to
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));

	// Setup Tank Mesh Components
	TankBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Body"));
	TankBody->SetupAttachment(RootComponent);
	TankTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Turret"));
	TankTurret->SetupAttachment(TankBody);
	TankBarrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Barrel"));
	TankBarrel->SetupAttachment(TankTurret);
	// Setup each of the wheels
	WheelLeftOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left One"));
	WheelLeftTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Two"));
	WheelLeftThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Three"));
	WheelLeftFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Four"));
	WheelRightOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right One"));
	WheelRightTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Two"));
	WheelRightThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Three"));
	WheelRightFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Four"));

	WheelLeftOne->SetupAttachment(TankBody);
	WheelLeftTwo->SetupAttachment(TankBody);
	WheelLeftThree->SetupAttachment(TankBody);
	WheelLeftFour->SetupAttachment(TankBody);
	WheelRightOne->SetupAttachment(TankBody);
	WheelRightTwo->SetupAttachment(TankBody);
	WheelRightThree->SetupAttachment(TankBody);
	WheelRightFour->SetupAttachment(TankBody);
}

// Called when the game starts or when spawned
void AHorizontalTankActor::BeginPlay()
{
	Super::BeginPlay();
	
	PreviousStartLocation = GetActorLocation();
	CurrentGoal = GetActorLocation() + FVector(MovementDistance, 0, 0);
}

// Called every frame
void AHorizontalTankActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	FVector Direction = CurrentGoal - GetActorLocation();
	Direction.Normalize();

	Direction *= MovementSpeed * DeltaTime;
	FVector NewLocation = GetActorLocation() + Direction;

	if (FVector::Distance(CurrentGoal, NewLocation) <= ToleranceThreshold) {
		NewLocation = CurrentGoal;
		CurrentGoal = PreviousStartLocation;
		PreviousStartLocation = NewLocation;
	}

	SetActorLocation(NewLocation);
}

