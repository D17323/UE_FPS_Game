// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "explosive.generated.h"

class UHealthComponent;

UCLASS()
class FPS_GAME_API Aexplosive : public AActor
{
	GENERATED_BODY()
	
public:	
	Aexplosive();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UHealthComponent* HealthComp;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnExplosiveDie(AActor* DamagedActor, AActor* DamageCauser);
};
