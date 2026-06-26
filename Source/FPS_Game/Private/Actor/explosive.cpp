// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/explosive.h"

#include "ActorComponent/HealthComponent.h"

// Sets default values
Aexplosive::Aexplosive()
{
	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
}

void Aexplosive::BeginPlay()
{
	Super::BeginPlay();
	
	if (HealthComp)
	{
		HealthComp->OnHealthOver.AddDynamic(this,&Aexplosive::OnExplosiveDie);
		
	}
}

/*void Aexplosive::OnExplosiveDie(AActor* DamagedActor, AActor* DamageCauser)
{
	
}*/



