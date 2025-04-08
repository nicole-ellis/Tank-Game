// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TurretActor.generated.h"

UCLASS()
class A01_TANKGAME_API ATurretActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATurretActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class AProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShootingDelay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FieldOfView;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TurretRange;

	UPROPERTY()
	AActor* TurretTarget;

	UPROPERTY(EditAnywhere)
	USceneComponent* BulletOffset;

	bool bCanShoot;
	float ReloadTimer;

	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* TankBody;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* TankTurret;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* TankBarrel;

	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelLeftOne;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelLeftTwo;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelLeftThree;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelLeftFour;
	
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelRightOne;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelRightTwo;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelRightThree;
	UPROPERTY(EditAnywhere,Category = "Tank Meshes")
		UStaticMeshComponent* WheelRightFour;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
