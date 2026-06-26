// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainUI.generated.h"

class UProgressBar;
class UTextBlock;
/**
 * 
 */
UCLASS()
class FPS_GAME_API UMainUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UMainUI(const FObjectInitializer& ObjectInitializer);
	
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable)
	void UpdateAmmo(int32 currentAmmo,int32 totalAmmo);
	
	UFUNCTION(BlueprintCallable)
	void UpdateHealth(float currentHealth, float maxHealth);
protected:
	UPROPERTY(meta=(BindWidget))
	UTextBlock* AmmoTextBlock;
	
	UPROPERTY(meta=(BindWidget))
	UProgressBar* HealthProgressBar;
	
};
