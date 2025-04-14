// Fill out your copyright notice in the Description page of Project Settings.


#include "MoveableTankActor.h"
#include "A01_TankGame.h"

// Sets default values
AMoveableTankActor::AMoveableTankActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MovementSpeed = 100;
	ToleranceThreshold = MovementSpeed/10;
	GoalIndex = 0;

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
void AMoveableTankActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMoveableTankActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(Waypoints.Num() == 0 || GoalIndex >= Waypoints.Num())
		return;

	FVector Direction = Waypoints[GoalIndex] - GetActorLocation();
	// UE_LOG(EnemyMovement, Display, TEXT("Moving Tank Actor: %s has a direction of: %s"), *GetName(), *Direction.ToString());
	Direction.Normalize();
	// UE_LOG(EnemyMovement, Display, TEXT("Moving Tank Actor: %s has a normalised direction of: %s"), *GetName(), *Direction.ToString());
	Direction *= MovementSpeed * DeltaTime;
	FVector NewLocation = GetActorLocation() + Direction;

	if(FVector::Distance(Waypoints[GoalIndex], NewLocation) <= ToleranceThreshold)
	{
		NewLocation = Waypoints[GoalIndex];
		GoalIndex++;

		// If we have reached the final waypoint, return to 0 and loop from the start
		if (GoalIndex >= Waypoints.Num())
		{
			GoalIndex = 0;
		}
	}

	SetActorLocation(NewLocation);
}