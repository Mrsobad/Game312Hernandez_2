// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ObjectiveWidget.generated.h"

/**
 * 
 */
UCLASS()
class NEWPROJECT_API UObjectiveWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintImplementableEvent)
		void UpdatematOBJ(float matsCollected);
	
	UFUNCTION(BlueprintImplementableEvent)
		void Updatebuildobj(float objectsBuilt);
};
