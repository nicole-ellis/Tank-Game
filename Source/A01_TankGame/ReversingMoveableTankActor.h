// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MoveableTankActor.h"
#include "ReversingMoveableTankActor.generated.h"

/**
 * 
 */
UCLASS()
class A01_TANKGAME_API AReversingMoveableTankActor : public AMoveableTankActor
{
	GENERATED_BODY()

public:
	// Override Tick in MoveableTankActor
	virtual void Tick(float DeltaTime) override;
	
protected:
	// True if array is reversed, false if array is not reversed
	bool bIsReversing = false;
};
