// Fill out your copyright notice in the Description page of Project Settings.

#include "GAS/Abilities/Enemy/EnemyRandomDebuffAbility.h"
#include "GameplayEffectDebuffStun.h"
#include "GameplayEffectDebuffDot.h"
#include "GameplayEffectDebuffSlowDuration.h"
#include "EnemyBase.h"

UEnemyRandomDebuffAbility::UEnemyRandomDebuffAbility()
{
}

void UEnemyRandomDebuffAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mDebuffs.Add(UGameplayEffectDebuffStun::StaticClass());
	mDebuffs.Add(UGameplayEffectDebuffDot::StaticClass());
	mDebuffs.Add(UGameplayEffectDebuffSlowDuration::StaticClass());

	// Entropic Singularities로 이동
	/*
	#include "GameplayEffectDebuffConfusion.h"
	mDebuffs.Add(UGameplayEffectDebuffConfusion::StaticClass());
	*/
	CastRandomDebuff();

	Release();
	//GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemyRandomDebuffAbility::CastRandomDebuff, 5.0f, true);
}

void UEnemyRandomDebuffAbility::CastRandomDebuff()
{
	int32 DebuffIndex = FMath::RandRange(0, mDebuffs.Num() - 1);

	//UE_LOG(LogTemp, Warning, TEXT("[0723] CastRandomDebuff() Called. DebuffName : %s"), *(mDebuffs[DebuffIndex].GetDefaultObject()->GetName()));

	APlayerCharacter* PC = mOwnerEnemy->GetTarget();
	if (!PC)
		return;

	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	UGameplayEffectLibrary::ApplyDebuffEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), mDebuffs[DebuffIndex], mCooldown, mSkillCoef, 0.0f); //TODO(현순) :: DT 연동
}

void UEnemyRandomDebuffAbility::Release()
{
	Super::Release();
}
