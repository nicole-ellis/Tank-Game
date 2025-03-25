// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemObject.h"

UItemObject::UItemObject()
{
	ItemName = FString("None");
	ItemDescription =FString("A Default Description");
}

void UItemObject::SetName(FString Name)
{
	ItemName = Name;
}

void UItemObject::SetDescription(FString Description)
{
	ItemDescription = Description;
}

FString UItemObject::GetName()
{
	return ItemName;
}

FString UItemObject::GetDescription()
{
	return ItemDescription;
}

void UItemObject::UseItem(AA01_TankGamePlayerPawn* Character)
{
}
