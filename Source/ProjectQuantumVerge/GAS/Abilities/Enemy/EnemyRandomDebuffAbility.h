// Filename: EnemyRandomDebuffAbility.h
// Description: 타겟에게 랜덤한 디버프 적용
// Author: 임현순
// Date: 2025-07-22
// Related: EnemyAbilityBase.h

#pragma once

#include "GAS/Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "GameplayEffectBase.h"
#include "EnemyRandomDebuffAbility.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyRandomDebuffAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemyRandomDebuffAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	void CastRandomDebuff();
public:
	virtual void Release() override;

protected:
	// [Var] mDebuffs
	// Description: 사용할 Debuff 종류
	TArray<TSubclassOf<UGameplayEffectBase>> mDebuffs;
	
};
