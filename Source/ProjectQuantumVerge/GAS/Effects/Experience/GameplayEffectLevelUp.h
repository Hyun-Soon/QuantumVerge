// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "AttributeSets/PlayerAttributeSet.h"
#include "GameplayEffectLevelUp.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectLevelUp : public UGameplayEffectBase
{
	GENERATED_BODY()
	

public:
    UGameplayEffectLevelUp()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::Instant;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UPlayerAttributeSet::GetLevelAttribute();    // 계산할 대상 어트리뷰트 -> 멤버 HP
        Modifier.ModifierOp = EGameplayModOp::Additive;                 // 계산방식 : 단순 가산식

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat CallerFloat;
        CallerFloat.DataName = FName("Data.LevelValue");
        FGameplayTag    GETag = TAG("Data.LevelValue");
        CallerFloat.DataTag = GETag;

        // ModifierMagnitude를 생성자 방식으로 초기화
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(CallerFloat);

        Modifiers.Add(Modifier);

        // 태그 구성
        // 이 GE 자체에 포함될 고유 태그 지정 (이 GE는 물리 피해를 뜻함)
        // InheritableOwnedTagsContainer.AddTag(FGameplayTag::RequestGameplayTag("Effect.Damage"));

        // 이 GE가 타겟에게 주는 상태 태그 → Debuff 효과로 분류됨
        // InheritableGameplayEffectTags.AddTag(FGameplayTag::RequestGameplayTag("State.Debuff"));
    }

};
