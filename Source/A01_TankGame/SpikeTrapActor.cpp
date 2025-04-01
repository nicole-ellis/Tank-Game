// Fill out your copyright notice in the Description page of Project Settings.


#include "SpikeTrapActor.h"

// Sets default values
ASpikeTrapActor::ASpikeTrapActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DamagePerSecond = 10;
	CollidingPlayer = nullptr;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	TrapMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Trap Mesh"));
	TrapMesh->SetupAttachment(RootComponent);
	DamageVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("Damage Volume"));
	DamageVolume->SetupAttachment(TrapMesh);
}

void ASpikeTrapActor::OnDamageOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		AA01_TankGamePlayerPawn* TempCharacter = Cast<AA01_TankGamePlayerPawn>(OtherActor);

		if(TempCharacter)
		{
			CollidingPlayer = TempCharacter;
			GetWorld()-> GetTimerManager().SetTimer(DamageTimer, this, &ASpikeTrapActor::DamageTime, 1, true);
		}
	}
}

void ASpikeTrapActor::OnDamageOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex)
{
	if (OtherActor == CollidingPlayer)
	{
		GetWorld()->GetTimerManager().ClearTimer(DamageTimer);
		CollidingPlayer = nullptr;
	}
}

void ASpikeTrapActor::DamageTime()
{
	if(CollidingPlayer)
	{
		CollidingPlayer->DamageTank(DamagePerSecond);
	}
}

// Called when the game starts or when spawned
void ASpikeTrapActor::BeginPlay()
{
	Super::BeginPlay();

	DamageVolume->OnComponentBeginOverlap.AddDynamic(this, &ASpikeTrapActor::OnDamageOverlapBegin);
	DamageVolume->OnComponentEndOverlap.AddDynamic(this, &ASpikeTrapActor::OnDamageOverlapEnd);
	
}

// Called every frame
void ASpikeTrapActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

