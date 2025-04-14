// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasicEnemyActor.generated.h"

UCLASS()
class A01_TANKGAME_API ABasicEnemyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABasicEnemyActor();
	
	UPROPERTY()
	AActor* Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EnemySpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageAmount;

	UFUNCTION()
	void OnEnemyCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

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

	// To control fire rate
	FTimerHandle ShootTimerHandle;

	UPROPERTY(EditAnywhere)
	float FireRate = 2.0f;
	UPROPERTY(EditAnywhere)
	float ShootingRange = 400.0f;
	UPROPERTY(EditAnywhere)
	
	int MaxAmmo = 10;
	int CurrentAmmo = 10;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class AProjectile> ProjectileClass;
};
