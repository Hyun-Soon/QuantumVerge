// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectNeutraPickedup.generated.h"

// [Class] UGameplayEffectNeutraPickedup
// Description: GE 에서 Neutra 자원 수집량을 반영합니다
// Usage: 경험치에 가산연산을 해줍니다. 
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectNeutraPickedup : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
	UGameplayEffectNeutraPickedup()
    {
        //한 번만 계산하고 끝나게 처리
        DurationPolicy = EGameplayEffectDurationType::Instant;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UPlayerAttributeSet::GetNeutraAttribute();     // 계산할 대상 어트리뷰트 -> 멤버 Neutra
        Modifier.ModifierOp = EGameplayModOp::Additive;                         // 계산방식 : 단순 가산식

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat CallerFloat;
        CallerFloat.DataName = FName("Data.NeutraValue");
        FGameplayTag    GETag = TAG("Data.NeutraValue");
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
