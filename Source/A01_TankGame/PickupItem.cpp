// Fill out your copyright notice in the Description page of Project Settings.


#include "PickupItem.h"
#include "A01_TankGamePlayerPawn.h"

// Sets default values
APickupItem::APickupItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	MeshComponent->SetupAttachment(RootComponent);

}

void APickupItem::OnOverlap(UPrimitiveComponent* OverlapComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor && OtherActor != this)
	{
		AA01_TankGamePlayerPawn* Tank = Cast<AA01_TankGamePlayerPawn>(OtherActor);

		if (Tank)
		{
			if (Tank->AddItem(Item))
			{
				Destroy();
			}
		}
	}
}

// Called when the game starts or when spawned
void APickupItem::BeginPlay()
{
	Super::BeginPlay();
	
	MeshComponent->OnComponentBeginOverlap.AddDynamic(this, &APickupItem::OnOverlap);

	if (!Item)
	{
		Item = NewObject<UItemObject>();
	}
}

// Called every frame
void APickupItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

