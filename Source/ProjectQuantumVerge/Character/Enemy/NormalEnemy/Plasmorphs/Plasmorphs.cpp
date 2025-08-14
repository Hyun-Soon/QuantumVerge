// Fill out your copyright notice in the Description page of Project Settings.


#include "Plasmorphs.h"
#include "Abilities/Enemy/EnemySizePulseAbility.h"

APlasmorphs::APlasmorphs()
{
//Debug
#if WITH_EDITOR
	mDebugColor = FColor::Orange;
#endif
}

void APlasmorphs::BeginPlay()
{
	Super::BeginPlay();

	//if (mASC)
	//{
	//	StartEnemyAbilities<UEnemySizePulseAbility>();
	//}
}
