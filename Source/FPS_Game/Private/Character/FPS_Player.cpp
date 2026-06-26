// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FPS_Player.h"

#include "Camera/CameraComponent.h"
#include "GameUI/MainUI.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerController/FPS_PlayerController.h"
#include "Weapon/WeaponBase.h"

AFPS_Player::AFPS_Player()
{
	ArmMesh = CreateDefaultSubobject<USkeletalMeshComponent>("ArmMesh");
	ArmMesh->SetupAttachment(RootComponent);
	PlayerCamera = CreateDefaultSubobject<UCameraComponent>("PlayerCamera");
	PlayerCamera->SetupAttachment(ArmMesh,TEXT("Head"));
}

void AFPS_Player::BeginPlay()
{
	Super::BeginPlay();
	
	if (MainUIClass)
	{
		AFPS_PlayerController* PC= Cast<AFPS_PlayerController>(UGameplayStatics::GetPlayerController(GetWorld(),0));
		MainUI = CreateWidget<UMainUI>(PC,MainUIClass);
		if (MainUI)
		{
			MainUI->AddToViewport();
		}
		
	}
	
	DefaultFOV = PlayerCamera->FieldOfView;
}

void AFPS_Player::OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser)
{
	Super::OnCharacterDie(DamagedActor, DamageCauser);
}

void AFPS_Player::SetAimFOV()
{
	if (GetWorld())
	{
		float InFieldOfView = FMath::FInterpTo(PlayerCamera->FieldOfView,75.0f,GetWorld()->GetDeltaSeconds(),8.0f);
		PlayerCamera->SetFieldOfView(InFieldOfView);
		GetWorld()->GetTimerManager().ClearTimer(AimTimerHandle);
	}
}	

void AFPS_Player::SetNormalFOV()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			AimTimerHandle,	
			this,
			&AFPS_Player::OutFOV,
			GetWorld()->GetDeltaSeconds(),
			true
		);
	}
}

void AFPS_Player::OutFOV()
{
	if (GetWorld())
	{
		float InFieldOfView = FMath::FInterpTo(PlayerCamera->FieldOfView,DefaultFOV,GetWorld()->GetDeltaSeconds(),8.0f);
		PlayerCamera->SetFieldOfView(InFieldOfView);
	}
	if (FMath::IsNearlyEqual(PlayerCamera->FieldOfView,DefaultFOV,0.1f))
	{
		GetWorld()->GetTimerManager().ClearTimer(AimTimerHandle);	
	}
}




