// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayEffectDamagePhysical.h
// Description: 물리 속성 피해를 일으키는 이펙트
// Author: 현승학
// Date: 2025-07-11
// Related: BaseAttributeSet.h, GameplayEffectBase.h

#pragma once

#include "GameplayEffectBase.h"
#include "AttributeSets/BaseAttributeSet.h"
#include "GameplayEffectDamagePhysical.generated.h"

// [Class] UGameplayEffectDamagePhysical
// Description: GE 에서 물리 데미지 이펙트를 구현합니다
// Usage: 물리 데미지를 처리하게됩니다. 우리의 게임에서 물리 데미지는 일반적으로 즉시 피해형입니다
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDamagePhysical : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
    UGameplayEffectDamagePhysical()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::Instant;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetHPAttribute();    // 계산할 대상 어트리뷰트 -> 멤버 HP
        Modifier.ModifierOp = EGameplayModOp::Additive;                 // 계산방식 : 단순 가산식
        
        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat CallerFloat;
        CallerFloat.DataName = FName("Data.Damage");
        FGameplayTag    DamageTag        = TAG("Data.Damage");
        CallerFloat.DataTag = DamageTag;
        
        //FSetByCallerFloat CallerFloat;
        //CallerFloat.DataTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
        
        // ModifierMagnitude를 생성자 방식으로 초기화
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(CallerFloat);

        Modifiers.Add(Modifier);
       
    }

};

