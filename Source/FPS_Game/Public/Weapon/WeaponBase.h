// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interafce/FireInterface.h"
#include "WeaponBase.generated.h"

class AFPS_PlayerController;
class ABulletDecal;
class AFPS_Player;
class UNiagaraSystem;

UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Firing UMETA(DisplayName = "Firing"),
	Reloading UMETA(DisplayName = "Reloading")
};

UCLASS()
class FPS_GAME_API AWeaponBase : public AActor, public IFireInterface
{
	GENERATED_BODY()
	
public:	

	AWeaponBase();

protected:

	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	USkeletalMeshComponent* WeaponMesh;
	
	//基本属性
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Weapon Attribute")
	int32 CurrentAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Weapon Attribute")
	int32 MagSize;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Weapon Attribute")
	int32 TotalAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Weapon Attribute")
	float BasicDamage;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Weapon Attribute")
	float FireRate;
	
	//开火蒙太奇
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* WeaponFire_Idle;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* WeaponFire_Walk;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* WeaponFire_Aim;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* PlayerFire_Idle;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* PlayerFire_Walk;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Fire Anim")
	UAnimMontage* PlayerFire_Aim;
	
	//换弹蒙太奇与音效
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reload")
	UAnimMontage* WeaponReload;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reload")
	UAnimMontage* PlayerReload;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reload")
	USoundBase* ReloadSound;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Reload")
	USoundBase* EmptySound;
	
	//击中音效
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Sound")
	USoundBase* HitSound_Dirt;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Sound")
	USoundBase* HitSound_Metal;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Sound")
	USoundBase* HitSound_Wood;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Sound")
	USoundBase* HitSound_Enemy;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Sound")
	USoundBase* HitSound_Concrete;
	
	//击中特效
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Effect")
	UNiagaraSystem* HitEffect_Dirt;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Effect")
	UNiagaraSystem* HitEffect_Metal;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Effect")
	UNiagaraSystem* HitEffect_Wood;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Effect")
	UNiagaraSystem* HitEffect_Enemy;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Hit Effect")
	UNiagaraSystem* HitEffect_Concrete;
	
	//弹孔效果
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bullet Decal")
	TSubclassOf<ABulletDecal> BulletDecalClass;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bullet Decal")
	UMaterialInterface* DecalMaterial_Concrete;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bullet Decal")
	UMaterialInterface* DecalMaterial_Metal;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bullet Decal")
	UMaterialInterface* DecalMaterial_Wood;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	USoundBase* FireSound;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float FireSoundVM = 0.6f;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TSubclassOf<AActor> CasingClass;
	
	UFUNCTION(BlueprintCallable)
	FVector GetAimSocketLocation();
	
	FTimerHandle FireTimerHandle;
	
	void FireInternal();//开火逻辑处理
	void FireAnim();
	void SpawnCasing();//生成弹壳
	void SetRecoil(AFPS_Player* Player);//后坐力逻辑
	void HitEffect(AFPS_Player* Player);
	void SetHitEffect(UNiagaraSystem* HitNiagaraSystem,USoundBase* HitEffectSound,UMaterialInterface* DecalMaterial,const FHitResult& HitResult) const;
	void CreateDamage(const FHitResult& Hit);
	
	
	UFUNCTION(BlueprintCallable)
	void Reload_Calculation();
	
	UPROPERTY(BlueprintReadOnly)
	AFPS_PlayerController* FPS_PC;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	EWeaponState WeaponState = EWeaponState::Idle;
	
	UFUNCTION()
	void StateSet(UAnimMontage* Montage, bool bInterrupted);
public:
	virtual void StartWeaponFire() override;
	void StopWeaponFire();
	void Reload();
	
	//开火特效
	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent)
	void SpawnFireSE();
};
