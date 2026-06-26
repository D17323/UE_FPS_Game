// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/FPS_AIControllerBase.h"
#include "NormalEnemyAIController.generated.h"

class UAISenseConfig_Touch;
class UAISenseConfig_Hearing;
class AFPS_Enemy;
class UAISenseConfig_Sight;
struct FAIStimulus;
/**
 * 
 */
UENUM(BlueprintType)
enum class ENormalEnemyAIAction : uint8
{
	Idle UMETA(DisplayName="Idle"),
	Walk UMETA(DisplayName="Walk"),
	Run UMETA(DisplayName="Run"),
	Attack UMETA(DisplayName="Attack")
};
UCLASS()
class FPS_GAME_API ANormalEnemyAIController : public AFPS_AIControllerBase
{
	GENERATED_BODY()
	
public:
	ANormalEnemyAIController();
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="BehaviorTree",meta=(AllowPrivateAccess="true"))
	UBehaviorTree* BehaviorTree;
		
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="BehaviorTree",meta=(AllowPrivateAccess="true"))
	UBlackboardComponent* BlackboardComp;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="AIPerception",meta=(AllowPrivateAccess="true"))
	UAIPerceptionComponent* PerceptionComp;
	
	UPROPERTY()
	UAISenseConfig_Sight* Sight_Config;
	
	UPROPERTY()
	UAISenseConfig_Hearing* Hearing_Config;
	
	UPROPERTY()
	UAISenseConfig_Touch* Touch_Config;
protected:
	void SetPerceptionSystem();
	
	UFUNCTION()
	void UpdateTargetBySense(AActor* Actor,FAIStimulus Stimulus);
	
	void SetSightConfig();
	void SetHearingConfig();
	//void SetTouchConfig();
	void UpdateSightSense(const AActor* Actor, const FAIStimulus& Stimulus) const;
	void UpdateHearingSense(const AActor* Actor, const FAIStimulus& Stimulus) const;
	//void UpdateTouchSense(const AActor* Actor, const FAIStimulus& Stimulus) const;

	
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ENormalEnemyAIAction FPS_NormalEnemyAction = ENormalEnemyAIAction::Idle;
	
	void UpdateSpeed(ENormalEnemyAIAction NormalEnemyAIAction);
	void StopBt();
	
	UPROPERTY(BlueprintReadOnly)
	AFPS_Enemy* Afps_Enemy;
	
	FORCEINLINE UBlackboardComponent* GetBlackboard() const { return Blackboard; }
};
