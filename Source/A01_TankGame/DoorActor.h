// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "A01_TankGamePlayerPawn.h"
#include "DoorActor.generated.h"

UCLASS()
class A01_TANKGAME_API ADoorActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoorActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* DoorTrigger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DoorDelay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationSpeed;

	float CurrentRotation;

	FTimerHandle OpenTimerHandle;
	UFUNCTION()
		void OnDoorActivate();

	bool bIsDoorOpen;

	UFUNCTION()
	void OnDoorTrigger(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
