// Fill out your copyright notice in the Description page of Project Settings.
// Filename: QuestManager.h
// Description: 플레이어 스킬 생성시 상속할 부모 클래스를 선언하는 헤더 파일. GAS 의 UGameplayAbility 를 기반으로 하고 있다
// Author: 현승학
// Date: 2025-07-11
// Related: GameplayAbility.h

#pragma once

#include "GameInfo.h"
#include "Abilities/GameplayAbility.h"
#include "PlayerAbilityBase.generated.h"

// [Class] UPlayerAbilityBase
// Description: 플레이어 스킬의 기본 뼈대입니다. 공통으로 사용되는 부분을 정의하거나 자동으로 처리할 지점들을 미리 정의합니다
// Usage: 각 스킬들은 UGameplayAbility 대신 이 것을 상속하여 생성할 것 입니다.
UCLASS()
class PROJECTQUANTUMVERGE_API UPlayerAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UPlayerAbilityBase();
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "GameplayEffect")
	TSubclassOf<UGameplayEffect>		mDamageEffectClass;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

public:
	//트리거된 능력들을 반환한다
	const TArray<FAbilityTriggerData>& GetAbilityTriggers()	const
	{
		return AbilityTriggers;
	}
};
