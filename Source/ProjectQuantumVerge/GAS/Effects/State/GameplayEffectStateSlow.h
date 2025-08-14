// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectStateSlow.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectStateSlow : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
    UGameplayEffectStateSlow()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        StackingType = EGameplayEffectStackingType::AggregateByTarget;
        
        StackLimitCount = 1;
        
       // 반복형인경우 새 인스턴스 때 Period 갱신 설정 = DOT 등
       // PeriodicInhibitionPolicy = EGameplayEffectPeriodInhibitionRemovedPolicy::;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetBaseSpeedAttribute();    // 계산할 대상 어트리뷰트 -> 멤버 HP
        Modifier.ModifierOp = EGameplayModOp::Multiplicitive;                 // 계산방식 : 곱셈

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
