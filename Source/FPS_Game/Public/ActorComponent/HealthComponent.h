// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthOver, AActor*, OwnerActor, AActor*, DamageCauser);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FPS_GAME_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHealthComponent();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	float MaxHealth;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float CurrentHealth;
	

public:
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UAnimMontage* DieMontage;
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UPhysicalMaterial* DeathPhysicalMaterial;
	
	UFUNCTION(BlueprintCallable)
	void ApplyDamage(float Damage, AActor* DamageCauser);
	
	UFUNCTION(BlueprintCallable)
	void Die(AActor* DamageCauser);
	
	UPROPERTY(BlueprintAssignable, Category = "Die Events")
	FOnHealthOver OnHealthOver;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bIsOwnerDead = false;
};
