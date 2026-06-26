// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/AttackPlayer.h"

#include "AI/NormalEnemyAIController.h"
#include "Character/FPS_Enemy.h"

UAttackPlayer::UAttackPlayer()
{
}

EBTNodeResult::Type UAttackPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ANormalEnemyAIController* AIC=Cast<ANormalEnemyAIController>(OwnerComp.GetAIOwner());
	if (!AIC) return EBTNodeResult::Failed;
	
	AFPS_Enemy* Enemy = Cast<AFPS_Enemy>(OwnerComp.GetAIOwner()->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;
	
	return EBTNodeResult::Succeeded;
}
