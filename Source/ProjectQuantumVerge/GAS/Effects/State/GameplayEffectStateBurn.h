// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayEffectStateBurn.h
// Description: 화상 상태이상 효과 클래스 
// Author: 현승학
// Date: 2025-07-31
// Related: QuestManager.h, QuestDataAsset

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectStateBurn.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectStateBurn : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
    UGameplayEffectStateBurn()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        StackingType = EGameplayEffectStackingType::AggregateByTarget;

        StackLimitCount = 1;

        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::RefreshOnSuccessfulApplication;

        // 반복형인경우 새 인스턴스 때 Period 갱신 설정 = DOT 등
        PeriodicInhibitionPolicy = EGameplayEffectPeriodInhibitionRemovedPolicy::ExecuteAndResetPeriod;
        
        // Period 및 Duration 은 전달한 스펙을 사용하기 때문에 정의하지 않음
        // 따라서 이 효과를 일으킨 어빌리티에 기반하여 동적으로 주입가능
        
         // 이펙트 강도 결정을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetBurnScaleAttribute();    // 계산할 대상 어트리뷰트 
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
