// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/FPS_Character.h"
#include "FPS_Enemy.generated.h"

class UBoxComponent;
class UCameraComponent;
/**
 * 
 */
UCLASS()
class FPS_GAME_API AFPS_Enemy : public AFPS_Character
{
	GENERATED_BODY()
	
public:
	AFPS_Enemy();
	
protected:
	virtual void BeginPlay() override;
	
	virtual void OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser) override;
private:
	UFUNCTION()
	void OnAttackBoxBeginOverlap(
		UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, 
		bool bFromSweep, 
		const FHitResult & SweepResult);
	
	UFUNCTION()
	void OnAttackBoxEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);
	
public:
	
	UFUNCTION()
	void StopBT();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bShouldAttack = false;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UAnimMontage* AttackMontage;
};
