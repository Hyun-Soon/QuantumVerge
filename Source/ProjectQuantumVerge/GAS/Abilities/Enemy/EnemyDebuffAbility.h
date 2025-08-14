// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "EnemyDebuffAbility.generated.h"

class UGameplayEffectBase;

UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyDebuffAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemyDebuffAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	void CastDebuff();
public:
	virtual void Release() override;

protected:
	// [Var] mDebuff
	// Description: 사용할 Debuff
	TSubclassOf<UGameplayEffectBase> mDebuff;
	
	
};
