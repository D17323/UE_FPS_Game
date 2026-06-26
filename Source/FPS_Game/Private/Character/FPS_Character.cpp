// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FPS_Character.h"

#include "ActorComponent/HealthComponent.h"

// Sets default values
AFPS_Character::AFPS_Character()
{
 
	HealthComp= CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));

}


void AFPS_Character::BeginPlay()
{
	Super::BeginPlay();
	
	if (HealthComp)
	{
		HealthComp->OnHealthOver.AddDynamic(this,&AFPS_Character::OnCharacterDie);
	}
}

void AFPS_Character::OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser)
{
	
}




