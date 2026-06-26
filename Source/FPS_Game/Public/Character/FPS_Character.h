// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPS_Character.generated.h"



class UHealthComponent;

UCLASS()
class FPS_GAME_API AFPS_Character : public ACharacter
{
	GENERATED_BODY()

public:
	AFPS_Character();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UHealthComponent* HealthComp;

	//FOnHealthOver* OnHealthOver;
	
public:
	UFUNCTION()
	virtual void OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser);
};
