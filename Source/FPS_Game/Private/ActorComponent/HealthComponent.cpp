// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorComponent/HealthComponent.h"

#include "Character/FPS_Player.h"
#include "GameUI/MainUI.h"


UHealthComponent::UHealthComponent()
{

}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
}

void UHealthComponent::ApplyDamage(float Damage, AActor* DamageCauser)
{
	if (CurrentHealth <= 0.0f)
		return;
	CurrentHealth = FMath::Clamp(CurrentHealth-Damage, 0.f, MaxHealth);
	
	if (AFPS_Player* OwnerChar = Cast<AFPS_Player>(GetOwner()))
		OwnerChar->MainUI->UpdateHealth(CurrentHealth,MaxHealth);
	
	if (CurrentHealth == 0.0f)
		Die(DamageCauser);
}

void UHealthComponent::Die(AActor* DamageCauser)
{
	if (bIsOwnerDead) return;
	bIsOwnerDead = true;
	OnHealthOver.Broadcast(GetOwner(),DamageCauser);
	
}


