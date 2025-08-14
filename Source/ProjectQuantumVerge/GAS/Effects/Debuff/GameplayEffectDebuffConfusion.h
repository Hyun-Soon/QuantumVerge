// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectDebuffConfusion.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDebuffConfusion : public UGameplayEffectBase
{
	GENERATED_BODY()
	
	UGameplayEffectDebuffConfusion()
	{
        // 효과 지속 타입을 설정.
        // Instant : 즉시 적용되고 끝남.(데미지에서 주로 사용)
        // HasDuration : 일정 시간 지속.(버프 등)
        // Infinite : 무한 지속(패시브 버프 등)
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        //각 타겟이 Stack을 계산
        StackingType = EGameplayEffectStackingType::None;
        //GE 최대 중첩 수
        //StackLimitCount = 1;
        //적용될 때마다 갱신
        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::NeverRefresh;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetConfuseThresholdAttribute();    // 계산할 대상 어트리뷰트 -> 멤버 HP
        Modifier.ModifierOp = EGameplayModOp::Additive;                 // 계산방식 : 단순 가산식

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat CallerFloat;
        CallerFloat.DataName = FName("Data.EffectStrength");
        FGameplayTag    EffectTag = TAG("Data.EffectStrength");
        CallerFloat.DataTag = EffectTag;

        //FSetByCallerFloat CallerFloat;
        //CallerFloat.DataTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));

        // ModifierMagnitude를 생성자 방식으로 초기화
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(CallerFloat);

        Modifiers.Add(Modifier);

	}
};
