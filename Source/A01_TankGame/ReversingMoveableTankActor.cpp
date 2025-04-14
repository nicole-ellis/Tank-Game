// Fill out your copyright notice in the Description page of Project Settings.


#include "ReversingMoveableTankActor.h"

void AReversingMoveableTankActor::Tick(float DeltaTime)
{
	// Do not call Super::Tick() as parent class handles movement

	// Stops loop if there are no waypoints OR if GoalIndex is out of range (as it reverses it can go into negatives)
	if(Waypoints.Num() == 0 || GoalIndex >= Waypoints.Num() || GoalIndex < 0)
		return;

	FVector Direction = Waypoints[GoalIndex] - GetActorLocation();
	Direction.Normalize();
	Direction *= MovementSpeed * DeltaTime;
	FVector NewLocation = GetActorLocation() + Direction;

	if(FVector::Distance(Waypoints[GoalIndex], NewLocation) <= ToleranceThreshold)
	{
		NewLocation = Waypoints[GoalIndex];

		if(!bIsReversing)
		{
			GoalIndex++;

			// Checks if it is outside the array, if so, start reversing from the second last waypoint to avoid repeating the last one
			if(GoalIndex >= Waypoints.Num())
			{	
				bIsReversing = true;
				GoalIndex = Waypoints.Num() - 2;
			}
		}
		
		else
		{
			GoalIndex--;
			
			// Goes forward through the array once we've reached the beginning
			if(GoalIndex < 0)
			{
				bIsReversing = false;
				GoalIndex = 1;
			}
		}	
	}

	SetActorLocation(NewLocation);
}