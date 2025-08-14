// Filename: GameplayEffectDebuffStun.h
// Description: Stun Debuff 부여하는 Effect
// Author: 임현순
// Date: 2025-07-22
// Related: GameplayEffectBase.h

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "GameplayEffectComponents/ChanceToApplyGameplayEffectComponent.h"
#include "GameplayEffectComponents/BlockAbilityTagsGameplayEffectComponent.h"
#include "GameplayEffectDebuffStun.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDebuffStun : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
    UGameplayEffectDebuffStun()
    {
        // 효과 지속 타입을 설정.
        // Instant : 즉시 적용되고 끝남.(데미지에서 주로 사용)
        // HasDuration : 일정 시간 지속.(버프 등)
        // Infinite : 무한 지속(패시브 버프 등)
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        //각 타겟이 Stack을 계산
        StackingType = EGameplayEffectStackingType::AggregateByTarget;
        //GE 최대 중첩 수
        StackLimitCount = 1;
        //적용될 때마다 갱신
        StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::RefreshOnSuccessfulApplication;


        // 지속 시간을 지정한다. HasDuration일 때만 사용된다.
        // 지속시간은 고정이 아닌 가변적인 데이터로 처리할 수 있어야 한다.
        FSetByCallerFloat	Caller;
        Caller.DataTag = FGameplayTag::RequestGameplayTag(TEXT("Data.Duration"));

        DurationMagnitude = FGameplayEffectModifierMagnitude(Caller);

        // 스턴 태그 부여.
        CachedGrantedTags.AddTag(FGameplayTag::RequestGameplayTag(TEXT("State.Stunned")));


        // GE 안에서 Stun 확률을 계산하지 말고,
        // Ability에서 확률 계산 후, GE 실행하는 방식으로 변경

        //// SetByCallerFloat 구조체 생성
        //FSetByCallerFloat CallerFloat;
        //FGameplayTag    StunChanceTag = FGameplayTag::RequestGameplayTag("Data.StunChance");
        //CallerFloat.DataTag = StunChanceTag;

        ////타겟에게 부여될 태그를 설정하는 컴포넌트
        //UTargetTagsGameplayEffectComponent* TagsComponent = CreateDefaultSubobject<UTargetTagsGameplayEffectComponent>(TEXT("TargetTagsComponent"));
        //GEComponents.Add(TagsComponent);
        //FInheritedTagContainer GrantedTags = TagsComponent->GetConfiguredTargetTagChanges();
        //GrantedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Stunned")));
        //TagsComponent->SetAndApplyTargetTagChanges(GrantedTags);

        ////타겟에게 이펙트를 적용할 확률을 설정하는 컴포넌트
        ////TODO(현순) :: 스턴 확률 Ability에서 동적으로 전달하는 법 찾아보기
        //UChanceToApplyGameplayEffectComponent* ChanceComponent = CreateDefaultSubobject<UChanceToApplyGameplayEffectComponent>(TEXT("ChanceComponent"));
        //GEComponents.Add(ChanceComponent);
        //FScalableFloat DynamicChance(0.1f); //Test //10%
        //DynamicChance.Curve.RowName = StunChanceTag.GetTagName();
        //ChanceComponent->SetChanceToApplyToTarget(DynamicChance);

        ////이 Effect가 적용되는 동안, Target이 사용하지 못하는 Ability Tag 지정
        //UBlockAbilityTagsGameplayEffectComponent* BlockComponent = CreateDefaultSubobject<UBlockAbilityTagsGameplayEffectComponent>(TEXT("BlockComponent"));
        //GEComponents.Add(BlockComponent);
        //FInheritedTagContainer BlockedTags = BlockComponent->GetConfiguredBlockedAbilityTagChanges();
        //BlockedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Skill")));
        //BlockComponent->SetAndApplyBlockedAbilityTagChanges(BlockedTags);


        ////GE를 적용하기 위해, 타겟에게 이미 적용되어 있어야 하는 태그를 설정하는 컴포넌트
        ///** Specifies tag requirements that the Target (owner of the Gameplay Effect) must have if this GE should apply or continue to execute */
        ////UTargetTagRequirementsGameplayEffectComponent* Requirements = CreateDefaultSubobject<UTargetTagRequirementsGameplayEffectComponent>(TEXT("RequirementTagsComponent"));
        ////GEComponents.Add(Requirements);
        ////...




    }
};
