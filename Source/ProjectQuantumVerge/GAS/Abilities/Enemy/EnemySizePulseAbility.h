// Filename: EnemySizePulseAbility.h
// Description: 주기적으로 Scale 변경하는 Ability
// Author: 임현순
// Date: 2025-07-19
// Related: EnemyAbilityBase.h

#pragma once

#include "GAS/Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "EnemySizePulseAbility.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UEnemySizePulseAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemySizePulseAbility();

protected:
	void UpdateScale();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

public:
	virtual void Release() override;

protected:
	// [Var] mElapsedTime
	// Description: 경과 시간
	float mElapsedTime = 0.0f;

	// [Var] mAngularFrequency
	// Description: 각진동수, 2PI / mCooltime
	// 이 Ability에서 Cooltime은 Period 역할
	float mAngularFrequency = 1.2f;

	// [Var] dt
	// Description: Size 업데이트 간격
	const float dt = 0.05f; // 20fps

	float mInitialRadius = 0.0f;
};

