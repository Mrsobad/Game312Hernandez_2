// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerChar.h"


// Sets default values
APlayerChar::APlayerChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	playerCamComp = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Cam"));

	playerCamComp->SetupAttachment(GetMesh(), "head");

	playerCamComp->bUsePawnControlRotation = true;

	//initializing resource arrays
	BuildingArray.SetNum(3);
	ResourcesArray.SetNum(6);
	ResourcesNameArray.Add(TEXT("Wood"));
	ResourcesNameArray.Add(TEXT("Stone"));
	ResourcesNameArray.Add(TEXT("Berry"));
	ResourcesNameArray.Add(TEXT("Tree"));
	ResourcesNameArray.Add(TEXT("Rock"));
	ResourcesNameArray.Add(TEXT("Bush"));

}

// Called when the game starts or when spawned
void APlayerChar::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle StatsTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(StatsTimerHandle, this, &APlayerChar::DecreaseStats, 2.0f, true);

	if (objWidget)
	{
		objWidget->Updatebuildobj(0.0f);
		objWidget->UpdatematOBJ(0.0f);
	}

}

// Called every frame
void APlayerChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	playerUI->UpdateBars(Health, Hunger, stamina);

	if (isBuilding)
	{
		if (spawnedPart)
		{
			FVector startLocation = playerCamComp->GetComponentLocation();
			FVector direction = playerCamComp->GetForwardVector() * 400.0f;
			FVector endLocation = startLocation + direction;
			spawnedPart->SetActorLocation(endLocation);
		}
	}

}

// Called to bind functionality to input
void APlayerChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis("MoveForward", this, &APlayerChar::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &APlayerChar::MoveRight);
	PlayerInputComponent->BindAxis("lookUp", this, &APlayerChar::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("turn", this, &APlayerChar::AddControllerYawInput);
	PlayerInputComponent->BindAction("JumpEvent", IE_Pressed, this, &APlayerChar::startJump);
	PlayerInputComponent->BindAction("JumpEvent", IE_Released, this, &APlayerChar::stopJump);
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &APlayerChar::FindObject);
	PlayerInputComponent->BindAction("RotPart", IE_Pressed, this, &APlayerChar::RotateBuilding);
}
//player movement functions
void APlayerChar::MoveForward(float axisValue)
{
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	AddMovementInput(Direction, axisValue);
}

void APlayerChar::MoveRight(float axisValue)
{
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);
	AddMovementInput(Direction, axisValue);
}

void APlayerChar::startJump()
{
	bPressedJump = true;
}

void APlayerChar::stopJump()
{
	bPressedJump = false;
}
//function to find objects in front of the player and interact with them
void APlayerChar::FindObject()
{
	FHitResult HitResult;
	FVector StartLocation = playerCamComp->GetComponentLocation();
	FVector Direction = playerCamComp->GetForwardVector() * 800.0f;
	FVector EndLocation = StartLocation + Direction;


	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.bTraceComplex = true;
	QueryParams.bReturnFaceIndex = true;

	if (! isBuilding)
	{
		//line trace to find objects in front of the player and interact with them if they are resources
		if (GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, QueryParams))
		{
			AResource_M* HitResource = Cast<AResource_M>(HitResult.GetActor());
			if (stamina > 5.0f)
			{
				if (HitResource)
				{
					FString hitName = HitResource->resourceName;
					int resourceValue = HitResource->resourceAmount;

					HitResource->TotalResource = HitResource->TotalResource - resourceValue;

					if (HitResource->TotalResource > resourceValue)
					{
						GiveResource(resourceValue, hitName);

						matsCollected = matsCollected + resourceValue;

						objWidget->UpdatematOBJ(matsCollected);

						check(GEngine != nullptr);
						GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Resource Collected"));

						UGameplayStatics::SpawnDecalAtLocation(GetWorld(), hitDecal, FVector(10.0f, 10.0f, 10.0f), HitResult.Location, FRotator(-90, 0, 0), 2.0f);

						SetStamina(-5.0f);
					}
					else
					{
						HitResource->Destroy();
						check(GEngine != nullptr);
						GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Resource Depleted"));
					}
				}
			}

		}

		
	}
	else
		{
			isBuilding = false;
			objectsBuilt = objectsBuilt + 1.0f;
			objWidget->Updatebuildobj(objectsBuilt);

		}

	
}
//functions to set player stats, decrease them over time, and give resources to the player
void APlayerChar::SetHealth(float amount)
{
	if (Health + amount < 100)
	{
		Health = Health + amount;
	}
}

void APlayerChar::SetHunger(float amount)
{
	if (Hunger + amount < 100)
	{
		Hunger = Hunger + amount;
	}
}

void APlayerChar::SetStamina(float amount)
{
	if (stamina + amount <= 100)
	{
		stamina = stamina + amount;
	}
}

void APlayerChar::DecreaseStats()
{
	if (Hunger > 0)
	{
		SetHunger(-1.0f);
	}

	SetStamina(5.0f);

	if (Hunger <= 0)
	{
		SetHealth(-3.0f);
	}

}
//function to give resources to the player based on the resource type and amount
void APlayerChar::GiveResource(float amount, FString resourceType)
{
	if (resourceType == "Wood")
	{
		ResourcesArray[0] = ResourcesArray[0] + amount;
	}

	if (resourceType == "Stone")
	{
		ResourcesArray[1] = ResourcesArray[1] + amount;
	}

	if (resourceType == "Berry")
	{
		ResourcesArray[2] = ResourcesArray[2] + amount;
	}

	if (resourceType == "Tree")
	{
		ResourcesArray[3] = ResourcesArray[3] + amount;
	}

	if (resourceType == "Rock")
	{
		ResourcesArray[4] = ResourcesArray[4] + amount;
	}

	if (resourceType == "Bush")
	{
		ResourcesArray[5] = ResourcesArray[5] + amount;
	}
}

void APlayerChar::UpdateResources(float woodAmount, float stoneAmount, FString buildObject)
{
	if (woodAmount <= ResourcesArray[0])
	{
		if (stoneAmount <= ResourcesArray[1])
		{
			ResourcesArray[0] = ResourcesArray[0] - woodAmount;
			ResourcesArray[1] = ResourcesArray[1] - stoneAmount;

			if (buildObject == "Wall")
			{
				BuildingArray[0] = BuildingArray[0] + 1;
			}

			if
				(buildObject == "Floor")
			{
				BuildingArray[1] = BuildingArray[1] + 1;
			}

			if (buildObject == "Ceiling")
			{
				BuildingArray[2] = BuildingArray[2] + 1;
			}
		}
	}
}

//function to spawn building parts in front of the player based on the building type 
// and if the player has enough building resources
void APlayerChar::spawnBuilding(int buildID, bool& isSuccess)
{
	if (!isBuilding)
	{
		if (BuildingArray[buildID] >= 1)
		{	
			isBuilding = true;
			FActorSpawnParameters spawnParams;
			FVector startLocation = playerCamComp->GetComponentLocation();
			FVector direction = playerCamComp->GetForwardVector() * 400.0f;
			FVector endLocation = startLocation + direction;
			FRotator myRot(0, 0, 0);

			BuildingArray[buildID] = BuildingArray[buildID] - 1;

			spawnedPart = GetWorld()->SpawnActor<ABuildingPart>(BuildingPartClass, endLocation, myRot, spawnParams);
			
			isSuccess = true;
		}
		
			isSuccess = false;

	}
}
//function to rotate building parts when building

void APlayerChar::RotateBuilding()
{
	if (isBuilding)
	{
		spawnedPart->AddActorWorldRotation(FRotator(0, 90, 0));
	}
}

