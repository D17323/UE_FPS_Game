// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletDecal.generated.h"

UCLASS()
class FPS_GAME_API ABulletDecal : public AActor
{
	GENERATED_BODY()
	
public:	
	ABulletDecal();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UDecalComponent* BulletDecal;
};
