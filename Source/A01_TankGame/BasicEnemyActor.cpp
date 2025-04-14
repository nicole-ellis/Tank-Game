// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicEnemyActor.h"
#include "A01_TankGamePlayerPawn.h"
#include "Kismet/KismetMathLibrary.h"
#include "Projectile.h"

// Sets default values
ABasicEnemyActor::ABasicEnemyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Target = nullptr;
	DamageAmount = 50;
	EnemySpeed = 200;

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

	float DistanceToPlayer = FVector::Dist(GetActorLocation(), Target->GetActorLocation());

	// Allows the enemy to shoot if in range of player and has ammo available
	if(DistanceToPlayer <= ShootingRange && CurrentAmmo > 0)
	{
		if(!GetWorld()->GetTimerManager().IsTimerActive(ShootTimerHandle))
		{
			// Logic for shooting
			FVector Direction = Target->GetActorLocation() - GetActorLocation();
			Direction.Normalize();

			FVector SpawnLocation = GetActorLocation();
			FRotator SpawnRotation = Direction.Rotation();
			

			AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, SpawnRotation);
			

			if (Projectile)
			{
				Projectile->Parent = this;
				CurrentAmmo--;
			}

			// Set cooldown 
			GetWorld()->GetTimerManager().SetTimer(ShootTimerHandle, FireRate, false);
		}
			return;
	}

	// Move toward player if not in range
	FVector Direction = Target->GetActorLocation() - GetActorLocation();
	Direction.Z = 0;
	Direction.Normalize();
	FVector NewLocation = GetActorLocation() + (Direction * EnemySpeed * DeltaTime);

	FRotator EnemyRotation = UKismetMathLibrary::MakeRotFromX(Direction);
	EnemyRotation.Pitch = 0;
	EnemyRotation.Roll = 0;
	SetActorLocationAndRotation(NewLocation, EnemyRotation);
}

