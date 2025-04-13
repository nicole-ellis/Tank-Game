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
		AffectedCharacter->TankSize += ShrinkAmount;
		Character->GetWorld()->GetTimerManager().SetTimer(BoostTimer, this, &UShrinkItem::OnShrinkEnd, ShrinkDuration, false);
	}
}

void UShrinkItem::OnShrinkEnd()
{
	if (AffectedCharacter)
	{
		AffectedCharacter->TankSize += ShrinkAmount;
		AffectedCharacter = nullptr;
	}
}