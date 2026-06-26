// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/FPS_Character.h"
#include "FPS_Player.generated.h"

class UMainUI;
class AWeaponBase;
class UCameraComponent;
/**
 * 
 */
UCLASS()
class FPS_GAME_API AFPS_Player : public AFPS_Character
{
	GENERATED_BODY()
	
public:
	AFPS_Player();
	
	friend class AWeaponBase;
protected:
	
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="FPS_PlayerCamera")
	UCameraComponent* PlayerCamera;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	USkeletalMeshComponent* ArmMesh;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<UMainUI> MainUIClass;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="FPS_PlayerCamera")
	float DefaultFOV = 105.0f;
	
	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent)
	void SpawnWeapon(TSubclassOf<AActor> WeaponClass);
	
	FTimerHandle AimTimerHandle;
	
	
	virtual void OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser) override;
public:
	void SetAimFOV();
	void SetNormalFOV();
	void OutFOV();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	AWeaponBase* WeaponBase;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UMainUI* MainUI;
};
