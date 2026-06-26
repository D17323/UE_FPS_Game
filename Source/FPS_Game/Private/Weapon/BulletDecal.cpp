// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/BulletDecal.h"

#include "Components/DecalComponent.h"

ABulletDecal::ABulletDecal()
{
 	BulletDecal = CreateDefaultSubobject<UDecalComponent>(TEXT("BulletDecal"));
	BulletDecal->SetupAttachment(RootComponent);
}

void ABulletDecal::BeginPlay()
{
	Super::BeginPlay();
	
}



