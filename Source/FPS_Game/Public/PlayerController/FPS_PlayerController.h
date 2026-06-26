// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "FPS_PlayerController.generated.h"

class AFPS_Player;
class UEnhancedInputLocalPlayerSubsystem;

UENUM(BlueprintType)
enum class EFPS_PlayerState : uint8
{
	Idle UMETA(DisplayName="Idle"),
	Walk UMETA(DisplayName="Walk"),
	Run UMETA(DisplayName="Run"),
	Aim UMETA(DisplayName="Aim"),
};
/**
 * 
 */
UCLASS()
class FPS_GAME_API AFPS_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	AFPS_PlayerController();
	virtual void BeginPlay() override;
	void Tick(float DeltaTime) override;
	
public:
	virtual void SetupInputComponent() override;
	
private:
	UPROPERTY()
	UEnhancedInputLocalPlayerSubsystem* Subsystem;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Input",meta=(AllowPrivateAccess=true))
	UInputMappingContext* DefaultInputMappingContext;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* LookAction;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* JumpAction;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* AimAction;
		
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* RunAction;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* FireAction;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="InputAction",meta=(AllowPrivateAccess=true))
	UInputAction* ReloadAction;
	
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJump();
	void StopJump();
	void Aim();
	void CancelAim();
	void Run();
	void CancelRun();
	void Fire();
	void StopFire();
	void Reload();
	
	void UpdatePlayerState();
	void UpdateMoveSpeed();
	float UpdateScopeSensitivity();
	
public:
	bool bIsRunning = false;
	bool bIsAiming = false;
	bool bIsFiring = false;
	bool bIsDead = false;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MoveX;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MoveY;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MouseSensitivity = 0.7f;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	EFPS_PlayerState FPS_PlayerState = EFPS_PlayerState::Idle;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	AFPS_Player* FPS_Player;
};
