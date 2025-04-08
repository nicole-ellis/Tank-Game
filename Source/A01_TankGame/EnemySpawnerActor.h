// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawnerActor.generated.h"

UCLASS()
class A01_TANKGAME_API AEnemySpawnerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemySpawnerActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class ABasicEnemyActor> EnemyClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* SpawnerMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawningDelay;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnRadius;
	UPROPERTY()
	AActor* EnemyTarget;
	FTimerHandle SpawnTimer;

	UFUNCTION()
		void SpawnEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
