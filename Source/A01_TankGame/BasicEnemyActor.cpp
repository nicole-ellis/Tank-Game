// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicEnemyActor.h"
#include "A01_TankGamePlayerPawn.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ABasicEnemyActor::ABasicEnemyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Target = nullptr;
	DamageAmount = 50;
	EnemySpeed = 200;

}

void ABasicEnemyActor::OnEnemyCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		if (AA01_TankGamePlayerPawn* Character = Cast<AA01_TankGamePlayerPawn>(OtherActor))
		{
			Character->DamageTank(DamageAmount);
		}
		Destroy();
	}
}

// Called when the game starts or when spawned
void ABasicEnemyActor::BeginPlay()
{
	Super::BeginPlay();

	TankBody->OnComponentBeginOverlap.AddDynamic(this,&ABasicEnemyActor::OnEnemyCollision);
	
}

// Called every frame
void ABasicEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(!Target)
		return;

	FVector Direction = Target->GetActorLocation() - GetActorLocation();
	Direction.Z = 0;
	Direction.Normalize();
	FVector NewLocation = GetActorLocation() + (Direction * EnemySpeed * DeltaTime);

	FRotator EnemyRotation = UKismetMathLibrary::MakeRotFromX(Direction);
	EnemyRotation.Pitch = 0;
	EnemyRotation.Roll = 0;
	SetActorLocationAndRotation(NewLocation, EnemyRotation);

}

