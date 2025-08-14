// Fill out your copyright notice in the Description page of Project Settings.


#include "Ions.h"
#include "EnemySlowAuraAbility.h"

AIons::AIons()
{
//Debug
#if WITH_EDITOR
	mDebugColor = FColor::Green;
#endif
}

void AIons::BeginPlay()
{
	Super::BeginPlay();

	//if (mASC)
	//{
	//	StartEnemyAbilities<UEnemySlowAuraAbility>();
	//}
}

void AIons::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

#if WITH_EDITORONLY_DATA

	if (CVarDebugLines.GetValueOnGameThread() == 1) // 값이 1이면 디버그 출력
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), 500.0f, 10, mDebugColor);
	}

#endif
}
