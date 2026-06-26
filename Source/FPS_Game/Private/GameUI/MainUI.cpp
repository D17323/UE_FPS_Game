// Fill out your copyright notice in the Description page of Project Settings.


#include "GameUI/MainUI.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

UMainUI::UMainUI(const FObjectInitializer& ObjectInitializer):Super(ObjectInitializer)
{
}

void UMainUI::NativeConstruct()
{
	Super::NativeConstruct();
}

void UMainUI::UpdateAmmo(int32 currentAmmo,int32 totalAmmo)
{
	FText AmmoText = FText::FromString(FString::Printf(TEXT("%d/%d"),currentAmmo,totalAmmo));
	
	AmmoTextBlock->SetText(AmmoText);
}

void UMainUI::UpdateHealth(float currentHealth, float maxHealth)
{
	HealthProgressBar->SetPercent(currentHealth/maxHealth);
}
