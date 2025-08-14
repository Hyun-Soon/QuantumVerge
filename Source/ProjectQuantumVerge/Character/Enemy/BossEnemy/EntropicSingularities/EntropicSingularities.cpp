// Fill out your copyright notice in the Description page of Project Settings.


#include "EntropicSingularities.h"
#include "EnemyShockWaveAbility.h"
#include "EnemyInstantSlowAuraAbility.h"

AEntropicSingularities::AEntropicSingularities()
{

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> FireMaterial(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/FXVarietyPack/Materials/MI_ky_storm01_fire.MI_ky_storm01_fire'"));
	if (FireMaterial.Succeeded())
	{
		mSphereMeshComp->SetMaterial(0, FireMaterial.Object);
	}

	/*static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DeathVFX(TEXT("/Script/Niagara.NiagaraSystem'/Game/ModularFireworks2/BackEnd/Niagara/Systems/System_PeonyPerfect.System_PeonyPerfect'"));
	if (DeathVFX.Succeeded())
		mDeathVFX = DeathVFX.Object;*/
}

void AEntropicSingularities::BeginPlay()
{
	Super::BeginPlay();

	//if (mASC)
	//{
	//	StartEnemyAbilities<UEnemyShockWaveAbility>();
	//	StartEnemyAbilities<UEnemyInstantSlowAuraAbility>();
	//}
}


