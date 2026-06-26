// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponBase.h"

#include "Camera/CameraComponent.h"
#include "Character/FPS_Player.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerController/FPS_PlayerController.h"
#include "NiagaraFunctionLibrary.h"
#include "ActorComponent/HealthComponent.h"
#include "Components/DecalComponent.h"
#include "GameUI/MainUI.h"
#include "Kismet/KismetMathLibrary.h"
#include "Weapon/BulletDecal.h"

AWeaponBase::AWeaponBase()
{
 	WeaponMesh=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);
	FPS_PC=Cast<AFPS_PlayerController>(UGameplayStatics::GetPlayerController(GetWorld(),0));
}

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}


void AWeaponBase::StartWeaponFire()
{
	if (WeaponState == EWeaponState::Idle)
	{
		if (CurrentAmmo>0)
		{
			FireInternal();
			if (GetWorld())
			{
				GetWorld()->GetTimerManager().SetTimer(
						FireTimerHandle,
						this,
						&AWeaponBase::FireInternal,
						FireRate,
						true,
						-1
				);
			}
			FPS_PC->bIsFiring=true;
			WeaponState=EWeaponState::Firing;
			if (FPS_PC->FPS_Player)
				MakeNoise(1,FPS_PC->FPS_Player,FVector(0,0,0),10000.f,"GunShotNoise");
		}
		if (TotalAmmo<=0)
			UGameplayStatics::PlaySound2D(GetWorld(),EmptySound);
	}
}

void AWeaponBase::StopWeaponFire()
{
	if (WeaponState==EWeaponState::Firing || WeaponState==EWeaponState::Idle)
	{
		if (GetWorld())
		{
			GetWorld()->GetTimerManager().ClearTimer(FireTimerHandle);
			WeaponState=EWeaponState::Idle;
			if (CurrentAmmo==0)
				Reload();
		}
	}

}

FVector AWeaponBase::GetAimSocketLocation()
{
	FVector AimSocketLocation = WeaponMesh->GetSocketLocation(FName("AimSocket"));
	
	return AimSocketLocation;
}

void AWeaponBase::FireInternal()
{
	if (CurrentAmmo>0)
	{
		FireAnim();
		SpawnFireSE();
		SpawnCasing();
		SetRecoil(FPS_PC->FPS_Player);
		HitEffect(FPS_PC->FPS_Player);
		
		CurrentAmmo--;
	}
	else
	{
		StopWeaponFire();
		//Reload();
	}
	if (FPS_PC->FPS_Player->MainUI)
		FPS_PC->FPS_Player->MainUI->UpdateAmmo(CurrentAmmo,TotalAmmo);
}

void AWeaponBase::FireAnim()
{
	UAnimInstance* WeaponAnimInstance = WeaponMesh->GetAnimInstance();
	//武器动画蒙太奇
	if (WeaponAnimInstance && FPS_PC)
	{
		switch (FPS_PC->FPS_PlayerState)
		{
		case EFPS_PlayerState::Idle:
			WeaponAnimInstance->Montage_Play(WeaponFire_Idle);
			break;
		case EFPS_PlayerState::Walk:
			WeaponAnimInstance->Montage_Play(WeaponFire_Walk);
			break;
		case EFPS_PlayerState::Run:
			break;
		case EFPS_PlayerState::Aim:
			WeaponAnimInstance->Montage_Play(WeaponFire_Aim);
			break;	
		default:
			break;
		}
	}
	
	//角色手臂动画蒙太奇
	if (FPS_PC && FPS_PC->FPS_Player)
	{
		UAnimInstance* PlayerAnimInstance = FPS_PC->FPS_Player->ArmMesh->GetAnimInstance();
		if (PlayerAnimInstance)
		{
			switch (FPS_PC->FPS_PlayerState)
			{
			case EFPS_PlayerState::Idle:
				PlayerAnimInstance->Montage_Play(PlayerFire_Idle);
				break;
			case EFPS_PlayerState::Walk:
				PlayerAnimInstance->Montage_Play(PlayerFire_Walk);
				break;
			case EFPS_PlayerState::Run:
				break;
			case EFPS_PlayerState::Aim:
				PlayerAnimInstance->Montage_Play(PlayerFire_Aim);
				break;	
			default:
				break;
			}
		}
	}
	if (FireSound)
		UGameplayStatics::PlaySound2D(GetWorld(),FireSound,FireSoundVM);
}

void AWeaponBase::SpawnCasing()
{
	FVector const SpawnLocation = WeaponMesh->GetSocketLocation(FName("Casing"));
	FRotator const SpawnRotation = WeaponMesh->GetSocketRotation(FName("Casing"));
	
	if (CasingClass)
		GetWorld()->SpawnActor<AActor>(CasingClass,SpawnLocation,SpawnRotation);
}

void AWeaponBase::SetRecoil(AFPS_Player* Player)
{
	//垂直、水平后坐
	if (Player)
	{
		Player->AddControllerPitchInput(-0.4f);
        Player->AddControllerYawInput(FMath::FRandRange(-0.1f, 0.1f));
	}
		
}

void AWeaponBase::HitEffect(AFPS_Player* Player)
{
	if (Player->PlayerCamera)
	{
		FVector StartLocation = Player->PlayerCamera->GetComponentLocation();
		FVector EndLocation = StartLocation + Player->PlayerCamera->GetForwardVector()*12000.f;
		
		FHitResult HitResult;
		FCollisionQueryParams CollisionQueryParams;
		CollisionQueryParams.AddIgnoredActor(this);
		CollisionQueryParams.bReturnPhysicalMaterial=true;
		
		bool hit=GetWorld()->LineTraceSingleByChannel(
			HitResult,
			StartLocation,
			EndLocation,
			ECC_Visibility,
			CollisionQueryParams
			);
		if (hit)
		{
			switch (HitResult.PhysMaterial->SurfaceType)
			{
			case SurfaceType_Default:
				SetHitEffect(HitEffect_Concrete,HitSound_Concrete,DecalMaterial_Concrete,HitResult);
				break;
			case SurfaceType1:
				SetHitEffect(HitEffect_Dirt,HitSound_Dirt,nullptr,HitResult);
				break;
			case SurfaceType2:
				SetHitEffect(HitEffect_Metal,HitSound_Metal,DecalMaterial_Metal,HitResult);
				break;
			case SurfaceType3:
				SetHitEffect(HitEffect_Wood,HitSound_Wood,DecalMaterial_Wood,HitResult);
				break;
			case SurfaceType4:
				SetHitEffect(HitEffect_Enemy,HitSound_Enemy,nullptr,HitResult);
				break;
			default:
				break;
			}
		}
		CreateDamage(HitResult);
	}
}

void AWeaponBase::SetHitEffect(UNiagaraSystem* HitNiagaraSystem, USoundBase* HitEffectSound, UMaterialInterface* DecalMaterial, const FHitResult& HitResult) const
{
	if (HitNiagaraSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			HitNiagaraSystem,
			HitResult.Location,
			UKismetMathLibrary::MakeRotFromX(HitResult.Normal));
		if (HitEffectSound)
			UGameplayStatics::PlaySoundAtLocation(GetWorld(),HitEffectSound,HitResult.Location,1.6f);
		if (DecalMaterial)
		{
			if (BulletDecalClass)
			{
				ABulletDecal* BDActor = GetWorld()->SpawnActor<ABulletDecal>(BulletDecalClass,HitResult.Location,UKismetMathLibrary::MakeRotFromX(HitResult.Normal));
				if (BDActor)
				{
					BDActor->SetActorScale3D(FVector(0.1f,0.1f,0.1f));
					BDActor->BulletDecal->SetDecalMaterial(DecalMaterial);
				}
			}
		}
	}
}

void AWeaponBase::CreateDamage(const FHitResult& Hit)
{
	AActor* HitActor = Hit.GetActor();
	if (!HitActor)
		return;
	
	UHealthComponent* HealthComp = HitActor->FindComponentByClass<UHealthComponent>();
	if (HealthComp)
	{
		float DamageMultiplier = 1.0f;
		if (Hit.BoneName.ToString().Contains("Head"))
			DamageMultiplier = 2.f;
		else if (Hit.BoneName.ToString().Contains("spine"))
			DamageMultiplier = 1.2f;
		else if (Hit.BoneName.ToString().Contains("arm"))
			DamageMultiplier = 0.7f;
		else if (Hit.BoneName.ToString().Contains("calf"))
			DamageMultiplier = 0.8f;
		
		float FinalDamage = BasicDamage*DamageMultiplier;
		HealthComp->ApplyDamage(FinalDamage,this);
	}
}

void AWeaponBase::Reload()
{
	if (WeaponState==EWeaponState::Idle)
	{
		WeaponState=EWeaponState::Reloading;
		if (CurrentAmmo<MagSize && TotalAmmo>0)
		{
			UAnimInstance* WeaponAnimInstance = WeaponMesh->GetAnimInstance();
			if (WeaponAnimInstance)
				WeaponAnimInstance->Montage_Play(WeaponReload);
			if (FPS_PC && FPS_PC->FPS_Player)
			{
				UAnimInstance* PlayerAnimInstance = FPS_PC->FPS_Player->ArmMesh->GetAnimInstance();
				if (PlayerAnimInstance)
				{
					FOnMontageEnded MontageEndedDelegate;
					MontageEndedDelegate.BindUObject(this, &AWeaponBase::StateSet);
					PlayerAnimInstance->Montage_Play(PlayerReload);
					PlayerAnimInstance->Montage_SetEndDelegate(MontageEndedDelegate,PlayerReload);
				}
			}
			UGameplayStatics::PlaySound2D(GetWorld(),ReloadSound);
		}
	}
	
}

void AWeaponBase::Reload_Calculation()
{
	if (TotalAmmo>=MagSize-CurrentAmmo)
	{
		TotalAmmo=TotalAmmo-MagSize+CurrentAmmo;
		CurrentAmmo=MagSize;
	}
	else
	{
		CurrentAmmo=CurrentAmmo+TotalAmmo;
		TotalAmmo=0;
	}
	if (FPS_PC->FPS_Player->MainUI)
		FPS_PC->FPS_Player->MainUI->UpdateAmmo(CurrentAmmo,TotalAmmo);
}

void AWeaponBase::StateSet(UAnimMontage* Montage, bool bInterrupted)
{
	WeaponState=EWeaponState::Idle;
}