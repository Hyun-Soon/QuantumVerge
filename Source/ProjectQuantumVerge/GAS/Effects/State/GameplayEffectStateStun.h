// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectStateStun.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectStateStun : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
    UGameplayEffectStateStun()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        StackingType = EGameplayEffectStackingType::AggregateByTarget;

        StackLimitCount = 1;

        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::RefreshOnSuccessfulApplication;

        // 반복형인경우 새 인스턴스 때 Period 갱신 설정 = DOT 등
        // PeriodicInhibitionPolicy = EGameplayEffectPeriodInhibitionRemovedPolicy::;

         // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetStunThresholdAttribute();    // 계산할 대상 어트리뷰트 -> 스턴 임계치
        Modifier.ModifierOp = EGameplayModOp::Additive;                                 // 계산방식 : 단순 가산식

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
