#include "PlayerController/FPS_PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Character/FPS_Player.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Weapon/WeaponBase.h"

AFPS_PlayerController::AFPS_PlayerController()
{
}

void AFPS_PlayerController::BeginPlay()
{
	Super::BeginPlay();

	Subsystem=ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(DefaultInputMappingContext,0);
	}
	FPS_Player=Cast<AFPS_Player>(GetPawn());
}

void AFPS_PlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdatePlayerState();
	UpdateMoveSpeed();
}

void AFPS_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent=Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AFPS_PlayerController::Move);
		EnhancedInputComponent->BindAction(LookAction,ETriggerEvent::Triggered,this,&AFPS_PlayerController::Look);
		EnhancedInputComponent->BindAction(JumpAction,ETriggerEvent::Started,this,&AFPS_PlayerController::StartJump);
		EnhancedInputComponent->BindAction(JumpAction,ETriggerEvent::Completed,this,&AFPS_PlayerController::StopJump);
		EnhancedInputComponent->BindAction(AimAction,ETriggerEvent::Triggered,this,&AFPS_PlayerController::Aim);
		EnhancedInputComponent->BindAction(AimAction,ETriggerEvent::Completed,this,&AFPS_PlayerController::CancelAim);
		EnhancedInputComponent->BindAction(RunAction,ETriggerEvent::Triggered,this,&AFPS_PlayerController::Run);
		EnhancedInputComponent->BindAction(RunAction,ETriggerEvent::Completed,this,&AFPS_PlayerController::CancelRun);
		EnhancedInputComponent->BindAction(FireAction,ETriggerEvent::Started,this,&AFPS_PlayerController::Fire);
		EnhancedInputComponent->BindAction(FireAction,ETriggerEvent::Completed,this,&AFPS_PlayerController::StopFire);
		EnhancedInputComponent->BindAction(ReloadAction,ETriggerEvent::Started,this,&AFPS_PlayerController::Reload);
	
	}
	else
	{
		UE_LOG(LogTemp,Warning,TEXT("No enhanced input component found!"));
	}
}

void AFPS_PlayerController::Move(const FInputActionValue& Value)
{
	FVector2D MoveVector=Value.Get<FVector2D>();

	const FRotator Rotation=GetControlRotation();
	const FRotator YawRotation(0,Rotation.Yaw,0);

	const FVector ForwardVector=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightVector=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardVector, MoveVector.Y);
	GetPawn()->AddMovementInput(RightVector, MoveVector.X);

	MoveX=MoveVector.Y;
	MoveY=MoveVector.X;
}

void AFPS_PlayerController::Look(const FInputActionValue& Value)
{
	FVector2D LookVector=Value.Get<FVector2D>();

	GetPawn()->AddControllerYawInput(LookVector.X*UpdateScopeSensitivity()*MouseSensitivity);
	GetPawn()->AddControllerPitchInput(LookVector.Y*UpdateScopeSensitivity()*MouseSensitivity);
}

void AFPS_PlayerController::StartJump()
{
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->Jump();
	}
	
}

void AFPS_PlayerController::StopJump()
{
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->StopJumping();
	}
	
}

void AFPS_PlayerController::Aim()
{
	bIsAiming=true;
	if (FPS_Player)
		FPS_Player->SetAimFOV();
}

void AFPS_PlayerController::CancelAim()
{
	bIsAiming=false;
	if (FPS_Player)
		FPS_Player->SetNormalFOV();
}

void AFPS_PlayerController::Run()
{
	bIsRunning=true;
}

void AFPS_PlayerController::CancelRun()
{
	bIsRunning=false;
}

void AFPS_PlayerController::Fire()
{
	if (!bIsFiring && !bIsDead && FPS_PlayerState!=EFPS_PlayerState::Run)
	{
		if (FPS_Player->WeaponBase != nullptr)
			FPS_Player->WeaponBase->StartWeaponFire();
	}
}

void AFPS_PlayerController::StopFire()
{
	FPS_Player->WeaponBase->StopWeaponFire();
	bIsFiring=false;
}

void AFPS_PlayerController::Reload()
{
	FPS_Player->WeaponBase->Reload();
}

void AFPS_PlayerController::UpdatePlayerState()
{
	if (bIsAiming)
	{
		FPS_PlayerState=EFPS_PlayerState::Aim;
	}
	else
	{
		ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn());
		if (MoveX > 0.f && PlayerCharacter && PlayerCharacter->GetVelocity().Size() > 0.f)
		{
			if (bIsRunning)
				FPS_PlayerState=EFPS_PlayerState::Run;
			else
				FPS_PlayerState=EFPS_PlayerState::Walk;
		}
		else
		{
			if (PlayerCharacter && PlayerCharacter->GetVelocity().Size() > 0.f)
			{
				FPS_PlayerState=EFPS_PlayerState::Walk;
			}
			else
			{
				FPS_PlayerState=EFPS_PlayerState::Idle;
			}
		}
	}
	/*if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			1,
			1.f,
			FColor::Blue,
			FString::Printf(TEXT("%s"),*UEnum::GetValueAsString(FPS_PlayerState))
		);
	}*/
}

void AFPS_PlayerController::UpdateMoveSpeed()
{
	ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn());
	
	if (PlayerCharacter)
	{
		switch (FPS_PlayerState)
		{
			case EFPS_PlayerState::Idle:
				MoveX=0.f;
				MoveY=0.f;
				//PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed=0.f;
				break;
			case EFPS_PlayerState::Walk:
				PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed=400.f;
				break;
			case EFPS_PlayerState::Run:
				PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed=800.f;
				break;
			case EFPS_PlayerState::Aim:
				PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed=200.f;
				break;	
			default:
				break;
		}
	}
	/*if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			1,
			1.f,
			FColor::Blue,
			FString::Printf(TEXT("%f"),MoveX)
		);
	}*/
}

float AFPS_PlayerController::UpdateScopeSensitivity()
{
	switch (FPS_PlayerState)
	{
		case EFPS_PlayerState::Idle:
			return 1.f;
		case EFPS_PlayerState::Walk:
			return 1.f;
		case EFPS_PlayerState::Run:
			return 1.f;
		case EFPS_PlayerState::Aim:
			return 0.4f;
		default:
			return 1.f;	
	}
}

