// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizontalTankActor.generated.h"

UCLASS()
class A01_TANKGAME_API AHorizontalTankActor : public AActor
{
	GENERATED_BODY()

public:		
	// Sets default values for this actor's properties
	AHorizontalTankActor();

	//MovementDistance represents how much the tank will move in world space
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MovementDistance;

	//MovementSpeed is how fast the tank will travel Per Second
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MovementSpeed;

	//ToleranceThreshold is how close the tank needs to get to the goal before we “snap” it into place
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ToleranceThreshold;

	//CurrentGoal is where the tank will be actively moving towards
	FVector CurrentGoal;

	//PreviousStartLocation is where the movement to the current goal started last time
	FVector PreviousStartLocation;

	// Creating static mesh component to hold each mesh, then nest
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
