// Fill out your copyright notice in the Description page of Project Settings.


#include "ShrinkItem.h"

#include "A01_TankGamePlayerPawn.h"

UShrinkItem::UShrinkItem()
{
	ItemName = "Shrink";
	ItemDescription = "Suspicious rune. Might make you smaller.";
	ShrinkAmount = 1.f;
	ShrinkDuration = 1.f;
}

void UShrinkItem::UseItem(AA01_TankGamePlayerPawn* Character)
{
	Super::UseItem(Character);

	if(Character)
	{
		AffectedCharacter = Character;
		OriginalScale = Character->GetActorScale3D();

		// To not allow player to stack shrink powerup
		if (OriginalScale.Equals(FVector(0.5f)))
			return;

		Character->SetActorScale3D(OriginalScale * 0.5f);
		
		Character->GetWorld()->GetTimerManager().SetTimer(ShrinkTimer, this, &UShrinkItem::OnShrinkEnd, ShrinkDuration, false);
	}
}

void UShrinkItem::OnShrinkEnd()
{
	if (AffectedCharacter)
	{
		AffectedCharacter->SetActorScale3D(OriginalScale);
		AffectedCharacter = nullptr;
	}
}