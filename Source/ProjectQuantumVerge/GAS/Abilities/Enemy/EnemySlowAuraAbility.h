// Filename: EnemySlowAuraAbility.h
// Description: Slow Debuff를 주는 Aura 생성
// Author: 임현순
// Date: 2025-07-20
// Related: EnemyAbilityBase.h

#pragma once

#include "GAS/Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "EnemySlowAuraAbility.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UEnemySlowAuraAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemySlowAuraAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION()
	void TickAura();

public:
	virtual void Release() override;
	
protected:
	UPROPERTY()
	UMaterialInstanceDynamic* mAuraDecalMID = nullptr;

	UPROPERTY(EditDefaultsOnly)
	UMaterialInterface* mAuraDecalMat = nullptr;

	UPROPERTY()
	UDecalComponent* mAuraDecalComp = nullptr;
};
