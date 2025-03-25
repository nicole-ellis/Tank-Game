// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ItemObject.generated.h"

class AA01_TankGamePlayerPawn;
/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, EditInlineNew, DefaultToInstanced)
class A01_TANKGAME_API UItemObject : public UObject
{
	GENERATED_BODY()

	protected:
		UPROPERTY(EditAnywhere, BlueprintReadWrite);
		FString ItemName;
		UPROPERTY(EditAnywhere, BlueprintReadWrite);
		FString ItemDescription;
	
	public:
	
		UItemObject();

		void SetName(FString Name);
		void SetDescription(FString Description);
	
		FString GetName();
		FString GetDescription();

		virtual void UseItem(AA01_TankGamePlayerPawn* Character);
};
