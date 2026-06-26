// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/FPS_Enemy.h"

#include "ActorComponent/HealthComponent.h"
#include "AI/NormalEnemyAIController.h"

AFPS_Enemy::AFPS_Enemy()
{
	/*
	TouchBox=CreateDefaultSubobject<UBoxComponent>(TEXT("TouchBox"));
	TouchBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TouchBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TouchBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TouchBox->SetupAttachment(RootComponent);
	TouchBox->OnComponentBeginOverlap.AddDynamic(this,&AFPS_Enemy::OnTouchBeginOverlap);
	TouchBox->OnComponentEndOverlap.AddDynamic(this,&AFPS_Enemy::OnTouchEndOverlap);
	*/
}

void AFPS_Enemy::BeginPlay()
{
	Super::BeginPlay();
	
	//HealthComp->OnHealthOver.AddDynamic(this,&AFPS_Enemy::OnCharacterDie);
}

void AFPS_Enemy::OnCharacterDie(AActor* DamagedActor, AActor* DamageCauser)
{
	Super::OnCharacterDie(DamagedActor, DamageCauser);
	StopBT();
	if (HealthComp->DieMontage)
	{	
		UAnimInstance* DieInstance = GetMesh()->GetAnimInstance();
		DieInstance->Montage_Play(HealthComp->DieMontage);
		FTimerHandle PauseTimer;
		GetWorldTimerManager().SetTimer(PauseTimer,[this,DieInstance]()
		{
			DieInstance->Montage_Pause(HealthComp->DieMontage);
		}, 2.8f, false);
	}
	FTimerHandle DestroyTimer;
	GetWorldTimerManager().SetTimer(DestroyTimer, [this]()
	{
		Destroy();
	}, 5.0f, false);
}

void AFPS_Enemy::OnAttackBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                         UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
}

void AFPS_Enemy::OnAttackBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

}


void AFPS_Enemy::StopBT()
{
	ANormalEnemyAIController* AIC=Cast<ANormalEnemyAIController>(GetController());
	if (AIC)
	{
		AIC->StopBt();
	}
}
