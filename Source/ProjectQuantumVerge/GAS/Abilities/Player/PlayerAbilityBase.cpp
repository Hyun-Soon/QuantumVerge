// Fill out your copyright notice in the Description page of Project Settings.
// Filename: QuestManager.cpp
// Description: 플레이어 스킬 생성시 상속할 부모 클래스를 선언하는 헤더 파일. GAS 의 UGameplayAbility 를 기반으로 하고 있다
// Author: 현승학
// Date: 2025-07-11
// Related: GameplayAbility.h,  PlayerAbilityBase.h

#include "PlayerAbilityBase.h"

UPlayerAbilityBase::UPlayerAbilityBase()
{
}

void UPlayerAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}