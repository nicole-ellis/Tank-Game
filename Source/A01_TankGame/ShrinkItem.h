// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "ShrinkItem.generated.h"

// Class to create shrink power up that allows the player to shrink to 50%
 
UCLASS()
class A01_TANKGAME_API UShrinkItem : public UItemObject
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShrinkAmount;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShrinkDuration;

	FTimerHandle ShrinkTimer;

	UPROPERTY(EditAnywhere)
	AA01_TankGamePlayerPawn* AffectedCharacter;

	FVector OriginalScale;

public:
	UShrinkItem();
	virtual void UseItem(AA01_TankGamePlayerPawn* Character) override;
	UFUNCTION()
		void OnShrinkEnd();
};

