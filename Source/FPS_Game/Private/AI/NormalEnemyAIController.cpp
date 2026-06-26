// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/NormalEnemyAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/FPS_Enemy.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Touch.h"
#include "Perception/AISense_Touch.h"

ANormalEnemyAIController::ANormalEnemyAIController()
{
	BlackboardComp=CreateDefaultSubobject<UBlackboardComponent>("BlackboardComp");
	PerceptionComp=CreateDefaultSubobject<UAIPerceptionComponent>("PerceptionComp");
	
	SetPerceptionSystem();
}

void ANormalEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
	if (PerceptionComp)
	{
		PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &ANormalEnemyAIController::UpdateTargetBySense);
	}
	if (BehaviorTree)
		RunBehaviorTree(BehaviorTree);
	
	Afps_Enemy = Cast<AFPS_Enemy>(GetPawn());
}

void ANormalEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (BlackboardComp && BehaviorTree->BlackboardAsset)
	{
		BlackboardComp->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	}
}

void ANormalEnemyAIController::SetPerceptionSystem()
{
	SetSightConfig();
	SetHearingConfig();
}

void ANormalEnemyAIController::UpdateTargetBySense(AActor* Actor, FAIStimulus Stimulus)
{
	UpdateSightSense(Actor,Stimulus);
	UpdateHearingSense(Actor,Stimulus);
}

void ANormalEnemyAIController::SetSightConfig()
{
	Sight_Config=CreateDefaultSubobject<UAISenseConfig_Sight>("Sight_Config");
	if (Sight_Config)
	{
		Sight_Config->SightRadius=1000.0f;
		Sight_Config->LoseSightRadius=Sight_Config->SightRadius+500.0f;
		Sight_Config->PeripheralVisionAngleDegrees=50.0f;
		Sight_Config->AutoSuccessRangeFromLastSeenLocation=50.0f;
		
		Sight_Config->DetectionByAffiliation.bDetectEnemies=true;
		Sight_Config->DetectionByAffiliation.bDetectFriendlies=true;
		Sight_Config->DetectionByAffiliation.bDetectNeutrals=true;
		
		PerceptionComp->SetDominantSense(Sight_Config->GetSenseImplementation());
		PerceptionComp->ConfigureSense(*Sight_Config);
	}
}

void ANormalEnemyAIController::SetHearingConfig()
{
	Hearing_Config=CreateDefaultSubobject<UAISenseConfig_Hearing>("HearingConfig");
	if (Hearing_Config)
	{
		Hearing_Config->HearingRange=3000.0f;
		Hearing_Config->DetectionByAffiliation.bDetectEnemies=true;
		Hearing_Config->DetectionByAffiliation.bDetectFriendlies=true;
		Hearing_Config->DetectionByAffiliation.bDetectNeutrals=true;
		
		PerceptionComp->ConfigureSense(*Hearing_Config);
	}
}


void ANormalEnemyAIController::UpdateSightSense(const AActor* Actor, const FAIStimulus& Stimulus) const 
{
	if (UAIPerceptionSystem::GetSenseClassForStimulus(GetWorld(),Stimulus)==UAISense_Sight::StaticClass())
	{
		if (Actor->ActorHasTag("Player") && Stimulus.WasSuccessfullySensed())
		{
			GetBlackboard()->SetValueAsBool("SeePlayer",true);
			GetBlackboard()->SetValueAsBool("IsHearing", true);
			
		}
		else
		{
			GetBlackboard()->SetValueAsBool("SeePlayer",false);
			GetBlackboard()->SetValueAsBool("IsHearing", false);
		}
	}
}

void ANormalEnemyAIController::UpdateHearingSense(const AActor* Actor, const FAIStimulus& Stimulus) const
{
	if (UAIPerceptionSystem::GetSenseClassForStimulus(GetWorld(),Stimulus)==UAISense_Hearing::StaticClass())
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			GetBlackboard()->SetValueAsBool("IsHearing", true);
			GetBlackboard()->SetValueAsVector("SoundLocation",Stimulus.StimulusLocation);
		}
		else
		{
			GetBlackboard()->SetValueAsBool("IsHearing", false);
		}
	}
}

void ANormalEnemyAIController::StopBt()
{
	UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(GetBrainComponent());
	if (BehaviorTreeComponent)
	{
		BehaviorTreeComponent->StopLogic(TEXT("AI Died"));
	}
}


void ANormalEnemyAIController::UpdateSpeed(ENormalEnemyAIAction NormalEnemyAIAction)
{
	Afps_Enemy = Cast<AFPS_Enemy>(GetPawn());
	if (Afps_Enemy)
	{
		switch (FPS_NormalEnemyAction)
		{
		case ENormalEnemyAIAction::Idle:
			Afps_Enemy->GetCharacterMovement()->MaxWalkSpeed=250.f;
			break;
		case ENormalEnemyAIAction::Walk:
			Afps_Enemy->GetCharacterMovement()->MaxWalkSpeed=250.f;
			break;
		case ENormalEnemyAIAction::Run:
			Afps_Enemy->GetCharacterMovement()->MaxWalkSpeed=600.f;
			break;
		case ENormalEnemyAIAction::Attack:
			
			break;
		default:
			break;
		}
	}
}
