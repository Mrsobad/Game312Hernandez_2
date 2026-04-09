// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "camera/CameraComponent.h"
#include "Resource_M.h"
#include "kismet/GameplayStatics.h"
#include "BuildingPart.h"
#include "PlayerWidget.h"
#include "ObjectiveWidget.h"
#include "PlayerChar.generated.h"

UCLASS()
class NEWPROJECT_API APlayerChar : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerChar();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//player movement functions created as UFUNCTION to be used in the input component
	UFUNCTION()
		void MoveForward(float axisValue);

	UFUNCTION()
		void MoveRight(float axisValue);

	UFUNCTION()
		void startJump();

	UFUNCTION()
		void stopJump();

	UFUNCTION()
		void FindObject();

	UFUNCTION(BlueprintCallable)
		void SetHealth(float amount);

	UFUNCTION(BlueprintCallable)
		void SetHunger(float amount);

	UFUNCTION(BlueprintCallable)
		void SetStamina(float amount);

	UFUNCTION()
		void DecreaseStats();

	UFUNCTION()
		void GiveResource(float amount, FString resourceType);

		//function to update player resources and building supplies when building objects

	UFUNCTION(BlueprintCallable)
		void UpdateResources(float woodAmount, float stoneAmount, FString buildObject);

		//function to spawn building objects based on the building ID

	UFUNCTION(BlueprintCallable)
		void spawnBuilding(int buildID, bool& isSuccess);

		//function to rotate building objects when building

	UFUNCTION()
		void RotateBuilding();
		
		
		
		//Uproperty variables for resources, player stats, and hit decal

		
	UPROPERTY(EditAnywhere, category = "Resources")
		int Wood;

	UPROPERTY(EditAnywhere, category = "Resources")
		int Stone;

	UPROPERTY(EditAnywhere, category = "Resources")
		int Berry;

	UPROPERTY(EditAnywhere, category = "Resources")
		int Tree;

	UPROPERTY(EditAnywhere, category = "Resources")
		int Rock;

	UPROPERTY(EditAnywhere, category = "Resources")
		int Bush;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resources")
		TArray<int> ResourcesArray;

	UPROPERTY(EditAnywhere, category = "Resources")
		TArray<FString> ResourcesNameArray;

	UPROPERTY(EditAnywhere, Category = "HitMaker")
		UMaterialInterface* hitDecal;

	UPROPERTY(VisibleAnywhere)
		UCameraComponent* playerCamComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Settings")
		float Health = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = "player settings")
		float Hunger = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = "player settings")
		float stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = "Building Supplies")
		TArray<int> BuildingArray;

	UPROPERTY()
		bool isBuilding;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
		TSubclassOf<ABuildingPart> BuildingPartClass;

	UPROPERTY()
		ABuildingPart* spawnedPart;

	UPROPERTY(Editanywhere, BlueprintReadWrite)
		UPlayerWidget* playerUI;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		UObjectiveWidget* objWidget;

	UPROPERTY()
		float objectsBuilt;

	UPROPERTY()
		float matsCollected;

	

	

};
