// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "MoveToRandomLocation.generated.h"

/**
 * 
 */

UCLASS(Blueprintable)
class FPS_GAME_API UMoveToRandomLocation : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UMoveToRandomLocation();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override; 
	
/*private:
	UPROPERTY(EditAnywhere, Category=TargetKey)
	FBlackboardKeySelector TargetLocationKey;*/
};
