// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "SpeedBoostItem.generated.h"

/**
 * 
 */
UCLASS()
class A01_TANKGAME_API USpeedBoostItem : public UItemObject
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpeedBoostAmount;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpeedBoostDuration;
	
	FTimerHandle BoostTimer;

	UPROPERTY(EditAnywhere)
	AA01_TankGamePlayerPawn* AffectedCharacter;

public:
	USpeedBoostItem();
	virtual void UseItem(AA01_TankGamePlayerPawn* Character) override;
	UFUNCTION()
		void OnSpeedBoostEnd();
};
