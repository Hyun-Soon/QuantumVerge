// Filename: EnemyTeleportAbility.h
// Description: Teleport 공격 Ability
// Author: 임현순
// Date: 2025-07-17
// Related: EnemyAbilityBase.h

#pragma once

#include "Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "Character/Enemy/EnemyBase.h"
#include "EnemyTeleportAbility.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyTeleportAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()

public:
	UEnemyTeleportAbility();

protected:
	// [Function] DecideTeleportOrPreview
	// Description: Teleport 위치를 나타낼지, Teleport를 수행할지 결정하는 함수
	void ShowTeleportIndicator();

	// [Function] ExecuteTeleport
	// Description: Enemy의 위치 순간이동
	void ExecuteTeleport();

	// [Function] DetectPlayer
	// Description: Teleport 공격 범위에 Player가 있으면 공격
	void TeleportAttack();



protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	virtual void Release() override;

protected:
	// [Var] TargetLocation
	// Description: 텔레포트 타겟 위치
	FVector mTargetLocation = FVector::ZeroVector;

	// [Var] TeleportIndicatorDecal
	// Description: 텔레포트 공격 위치 표시
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UMaterialInterface> mTeleportIndicateDecal;

	UPROPERTY(VisibleAnywhere)
	TSoftObjectPtr<UNiagaraSystem> mTeleportNiaSys;

	UPROPERTY(VisibleAnywhere)
	TSoftObjectPtr<USoundBase> mTeleportSound;

	UDecalComponent* mSpawnedDecal = nullptr;
};