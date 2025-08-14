// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayEffectDamageOnTimeFire.h
// Description: 화상 주기적인 데미지 이펙트
// Author: 현승학
// Date: 2025-07-31
// Related: GameplayEffectBase.h

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectDamageOnTimeFire.generated.h"

// [Class] UGameplayEffectDamageOnTimeFire
// Description: 주기적인 데미지인 화상피해 이펙트입니다
// Usage: 전달 받은 데미지 강도를 전달받은 지속시간에 걸쳐 전달받은 Period 로 발생시킵니다.  1개만 누적가능하며 이전 효과를 덮어씁니다.
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDamageOnTimeFire : public UGameplayEffectBase
{
	GENERATED_BODY()
	

public:
    UGameplayEffectDamageOnTimeFire()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        StackingType = EGameplayEffectStackingType::AggregateByTarget;

        StackLimitCount = 10;

        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::NeverRefresh;

        // Dot 를 주기적으로 입혀야 하므로 리셋하지 않음
        PeriodicInhibitionPolicy = EGameplayEffectPeriodInhibitionRemovedPolicy::NeverReset;

        // Period 및 Duration 은 전달한 스펙을 사용하기 때문에 정의하지 않음
        // 따라서 이 효과를 일으킨 어빌리티에 기반하여 동적으로 주입가능

         // 이펙트 강도 결정을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetHPAttribute();    // 계산할 대상 어트리뷰트 
        Modifier.ModifierOp = EGameplayModOp::Additive;                 // 계산방식 : 단순 가산식

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat CallerFloat;
        CallerFloat.DataName = FName("Data.Damage.Dot");
        FGameplayTag    EffectTag = TAG("Data.Damage.Dot");
        CallerFloat.DataTag = EffectTag;

        //FSetByCallerFloat CallerFloat;
        //CallerFloat.DataTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));

        // ModifierMagnitude를 생성자 방식으로 초기화
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(CallerFloat);

        Modifiers.Add(Modifier);

    }

	
	
};
