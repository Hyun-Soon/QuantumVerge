// Filename: GameplayEffectDebuffSlowDuration.h
// Description: Slow를 부여하는 Effect
// Author: 임현순
// Date: 2025-07-20
// Related: GameplayEffectBase.h

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "AttributeSets/BaseAttributeSet.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "GameplayEffectComponents/TargetTagRequirementsGameplayEffectComponent.h"
#include "GameplayEffectDebuffSlowDuration.generated.h"

// [Class] GameplayEffectDebuffSlowDuration
// Description: 지속시간이 있는 감속 효과를 부여하는 이펙트.
//              감속률 및 지속시간 동적으로 설정 가능(SetByCaller)
//              
// Usage: 대상에게 이동속도 감소 디버프 및 "State.Slow" 태그 부여
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDebuffSlowDuration : public UGameplayEffectBase
{
    GENERATED_BODY()

public:
    UGameplayEffectDebuffSlowDuration()
    {
        DurationPolicy = EGameplayEffectDurationType::HasDuration;
        DurationMagnitude = FScalableFloat(1.0f); //Set By Ability

        //스택을 카운트하는 주체
        StackingType = EGameplayEffectStackingType::AggregateByTarget;
        //GE 최대 중첩 수
        StackLimitCount = 1;
        //적용될 때마다 갱신
        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::NeverRefresh;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetBaseSpeedAttribute();    // 계산할 대상 어트리뷰트 -> BaseSpeed
        Modifier.ModifierOp = EGameplayModOp::Multiplicitive;                 // 계산방식 : 배율
        
        // 지속시간 설정
        FSetByCallerFloat	DurationCaller;
        DurationCaller.DataTag = FGameplayTag::RequestGameplayTag(TEXT("Data.Duration"));
        DurationMagnitude = FGameplayEffectModifierMagnitude(DurationCaller);

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat SlowRatioCaller;
        FGameplayTag    SlowTag = FGameplayTag::RequestGameplayTag("Data.Ratio");
        //DataTag를 사용하여 SlowRatio 설정
        SlowRatioCaller.DataTag = SlowTag;

        // ModifierMagnitude를 생성자 방식으로 초기화
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SlowRatioCaller);
        Modifiers.Add(Modifier);

        //타겟에게 부여될 태그를 설정하는 컴포넌트
        //** UE 5.3 이후 이 방식 사용
        UTargetTagsGameplayEffectComponent* TagsComponent = CreateDefaultSubobject<UTargetTagsGameplayEffectComponent>(TEXT("TargetTagsComponent"));
        GEComponents.Add(TagsComponent);
        FInheritedTagContainer Tags = TagsComponent->GetConfiguredTargetTagChanges();
        Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Slow.Duration")));
        TagsComponent->SetAndApplyTargetTagChanges(Tags);

        //GE를 적용하기 위해, 타겟에게 이미 적용되어 있어야 하는 태그를 설정하는 컴포넌트
        /** Specifies tag requirements that the Target (owner of the Gameplay Effect) must have if this GE should apply or continue to execute */
        //UTargetTagRequirementsGameplayEffectComponent* Requirements = CreateDefaultSubobject<UTargetTagRequirementsGameplayEffectComponent>(TEXT("RequirementTagsComponent"));
        //GEComponents.Add(Requirements);
        //...
    }
};
