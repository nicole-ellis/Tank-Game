// Fill out your copyright notice in the Description page of Project Settings.


#include "DoorActor.h"
#include "A01_TankGamePlayerPawn.h"

// Sets default values
ADoorActor::ADoorActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;	

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door Mesh"));
	DoorTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Door Trigger"));

	DoorMesh->SetupAttachment(RootComponent);
	DoorTrigger->SetupAttachment(RootComponent);

	RotationSpeed = 500;
	CurrentRotation = 0;
	MaxRotation = 90;
	bIsDoorOpen = false;
	DoorDelay = 0.25;
}

void ADoorActor::OnDoorActivate()
{
	bIsDoorOpen = true;
}

void ADoorActor::OnDoorTrigger(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor && OtherActor != this)
	{
		if(AA01_TankGamePlayerPawn* Character = Cast<AA01_TankGamePlayerPawn>(OtherActor))
		{
			GetWorld()->GetTimerManager().SetTimer(OpenTimerHandle, this, &ADoorActor::OnDoorActivate, DoorDelay, false);
		}
	}
}

// Called when the game starts or when spawned
void ADoorActor::BeginPlay()
{
	Super::BeginPlay();

	DoorTrigger->OnComponentBeginOverlap.AddDynamic(this, &ADoorActor::OnDoorTrigger);
	
}

// Called every frame
void ADoorActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(bIsDoorOpen && CurrentRotation < MaxRotation)
	{
		float RotationAmount = RotationSpeed * DeltaTime;
		CurrentRotation += RotationAmount;

		FRotator NewRotation = FRotator(0, -RotationAmount, 0);
		AddActorLocalRotation(NewRotation);
	}
}

