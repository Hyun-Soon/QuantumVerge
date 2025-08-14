// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "EnemyAbilityBase.h"
#include "EnemyShockWaveAbility.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyShockWaveAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemyShockWaveAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION()
	void ShockWave();

	void ExpandWave();

public:
	virtual void Release() override;

protected:
	UPROPERTY()
	UMaterialInstanceDynamic* mAuraDecalMID = nullptr;

	UPROPERTY(EditDefaultsOnly)
	UMaterialInterface* mAuraDecalMat = nullptr;

	UPROPERTY()
	UDecalComponent* mWaveDecal = nullptr;

	TSoftObjectPtr<UNiagaraSystem> mShockWaveNiaSys;
	TSoftObjectPtr<USoundBase> mShockWaveSound;
	
	float mWaveRadius = 0.0f;

	//mAttackRange = mWaveRadius_0 + mWaveDt * mWaveSpeed;
	float mWaveDt = 0.1f;
	float mWaveSpeed = 1000.0f;

	bool bHitPlayer = false;

	FTimerHandle mWaveExpandTimerHandle;
};
