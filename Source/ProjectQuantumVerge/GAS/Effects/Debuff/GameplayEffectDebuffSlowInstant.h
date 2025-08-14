// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "GameplayEffectDebuffSlowInstant.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDebuffSlowInstant : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
	UGameplayEffectDebuffSlowInstant()
	{
        DurationPolicy = EGameplayEffectDurationType::Instant;
        //DurationMagnitude = FScalableFloat(1.0f); //Set By Ability

        //타겟 당 카운트
        StackingType = EGameplayEffectStackingType::AggregateByTarget;
        //GE 최대 중첩 수
        //StackLimitCount = 1;
        //적용될 때마다 갱신
        //StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::NeverRefresh;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetBaseSpeedAttribute();    // 계산할 대상 어트리뷰트 -> BaseSpeed
        Modifier.ModifierOp = EGameplayModOp::Multiplicitive;                 // 계산방식 : 배율

        // 지속시간 설정
        /*FSetByCallerFloat	DurationCaller;
        DurationCaller.DataTag = FGameplayTag::RequestGameplayTag(TEXT("Data.Duration"));
        DurationMagnitude = FGameplayEffectModifierMagnitude(DurationCaller);*/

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
        //UTargetTagsGameplayEffectComponent* TagsComponent = CreateDefaultSubobject<UTargetTagsGameplayEffectComponent>(TEXT("TargetTagsComponent"));
        //GEComponents.Add(TagsComponent);
        //FInheritedTagContainer Tags = TagsComponent->GetConfiguredTargetTagChanges();
        //Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Slow.Instant")));
        //TagsComponent->SetAndApplyTargetTagChanges(Tags);

        //적용되어 있는 다른 Effect를 Query를 통해 제거
        //URemoveOtherGameplayEffectComponent* RemoveTagComponent = CreateDefaultSubobject<URemoveOtherGameplayEffectComponent>(TEXT("RemoveTagsComponent"));;
        //GEComponents.Add(RemoveTagComponent);
        //FGameplayTagQuery RemoveQuery = FGameplayTagQuery::BuildQuery(FGameplayTagQueryExpression().AddTag(FGameplayTag::RequestGameplayTag("State.Slow.Instant")));
        //FGameplayEffectQuery EffectQuery;
        ////EffectQuery.EffectDefinition = UGameplayEffectDebuffSlowInstant::StaticClass();
        //RemoveTagComponent->RemoveGameplayEffectQueries.Add(EffectQuery);

        //GE를 적용하기 위해, 타겟에게 이미 적용되어 있어야 하는 태그를 설정하는 컴포넌트
        /** Specifies tag requirements that the Target (owner of the Gameplay Effect) must have if this GE should apply or continue to execute */
        //UTargetTagRequirementsGameplayEffectComponent* Requirements = CreateDefaultSubobject<UTargetTagRequirementsGameplayEffectComponent>(TEXT("RequirementTagsComponent"));
        //GEComponents.Add(Requirements);
        //...
	}
	
	
};
