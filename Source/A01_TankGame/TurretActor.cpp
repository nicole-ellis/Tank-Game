// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretActor.h"
#include "Projectile.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ATurretActor::ATurretActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create a Root Component to attach everything to
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));

	// Setup Tank Mesh Components
	TankBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Body"));
	TankBody->SetupAttachment(RootComponent);
	TankTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Turret"));
	TankTurret->SetupAttachment(TankBody);
	TankBarrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Barrel"));
	TankBarrel->SetupAttachment(TankTurret);
	
	// Setup each of the wheels. These are attached to the tank body
	WheelLeftOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left One"));
	WheelLeftTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Two"));
	WheelLeftThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Three"));
	WheelLeftFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Four"));
	WheelRightOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right One"));
	WheelRightTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Two"));
	WheelRightThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Three"));
	WheelRightFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Four"));
	
	BulletOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Bullet Offset"));
	BulletOffset->SetupAttachment(TankBarrel);

	WheelLeftOne->SetupAttachment(TankBody);
	WheelLeftTwo->SetupAttachment(TankBody);
	WheelLeftThree->SetupAttachment(TankBody);
	WheelLeftFour->SetupAttachment(TankBody);
	WheelRightOne->SetupAttachment(TankBody);
	WheelRightTwo->SetupAttachment(TankBody);
	WheelRightThree->SetupAttachment(TankBody);
	WheelRightFour->SetupAttachment(TankBody);
	
	ShootingDelay = 5;
	bCanShoot = true;
	FieldOfView = 45;
	TurretRange = 1000;
}

// Called when the game starts or when spawned
void ATurretActor::BeginPlay()
{
	Super::BeginPlay();

	TurretTarget = GetWorld()->GetFirstPlayerController()->GetPawn();
}

// Called every frame
void ATurretActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(!bCanShoot)
	{
		ReloadTimer += DeltaTime;
		if(ReloadTimer >= ShootingDelay)
		{
			bCanShoot = true;
			ReloadTimer = 0;
		}
	}

	if(!TurretTarget)
		return;
	if (!ProjectileClass)
		return;

	// Check if we can shoot AND if the target is in range of being shot
	if(FVector::Distance(GetActorLocation(), TurretTarget->GetActorLocation()) <= TurretRange)
	{
		FVector Location = GetActorLocation();
		FVector Direction = TurretTarget->GetActorLocation() - Location;
		Direction.Normalize();
		FVector Forward = GetActorForwardVector();

		float RotationAngleRad = FMath::Acos(Forward.Dot(Direction));

		float RotationAngleDeg = FMath::RadiansToDegrees(RotationAngleRad);

		// If the player is within FOV
		if(RotationAngleDeg <= FieldOfView)
		{
			FRotator XRotation = UKismetMathLibrary::MakeRotFromX(Direction);
			TankTurret->SetRelativeRotation(XRotation - GetActorRotation());
			
			if (bCanShoot)
			{
				FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
				SpawnParameters.bNoFail = false;
				SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

				FVector SpawnLocation = BulletOffset->GetComponentLocation();
				FRotator ProjectileRot = Direction.Rotation();
				AProjectile* Projectile = Cast<AProjectile>(GetWorld()->SpawnActor(ProjectileClass, &SpawnLocation, &ProjectileRot, SpawnParameters));

				if (Projectile)
				{
					Projectile->Parent = this;
					bCanShoot = false;
				}
			}
		}
	}
}

