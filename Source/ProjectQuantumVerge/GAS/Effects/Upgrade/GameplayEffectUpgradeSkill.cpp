// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Effects/Upgrade/GameplayEffectUpgradeSkill.h"

// 이 이펙트 정의하기
UGameplayEffectUpgradeSkill::UGameplayEffectUpgradeSkill()
{
    // 이 게임플레이 이펙트는,
    //   1. 무한히 지속되어야 하고 
    //   2. 플레이어의 ASC 에 각 인스턴스로 존재할 것 이다.
    //   3. 시간 리셋은 필요 없다
    DurationPolicy = EGameplayEffectDurationType::Infinite;
    StackingType = EGameplayEffectStackingType::None;
    StackLimitCount = 0; // 무제한 (아니면 최대 스택 수 지정)
    StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::NeverRefresh;

    // 설계 상 업그레이드에 해당하는 태그들 미리 정의
    const FName TagNames[] = {
        "Data.Upgrade.ProjectileCount",
        "Data.Upgrade.DamagePercent",
        "Data.Upgrade.DamageFlat",
        "Data.Upgrade.ExpandRadius",
        "Data.Upgrade.PierceCount",
        "Data.Upgrade.ChainCount"
    };

    // 태그에 매칭시킬 업그레이드와 연결하는 어트리뷰트들
    const TArray<FGameplayAttribute> Attributes = {
        UPlayerSkillAttributeSet::GetAddedProjectileCountAttribute(),
        UPlayerSkillAttributeSet::GetAddedDamageMultiplierAttribute(),
        UPlayerSkillAttributeSet::GetAddedFlatDamageBonusAttribute(),
        UPlayerSkillAttributeSet::GetAddedProjectileRadiusAttribute(),
        UPlayerSkillAttributeSet::GetAddedPierceCountAttribute(),
        UPlayerSkillAttributeSet::GetAddedChainCountAttribute()
    };

    for (int32 i = 0; i < Attributes.Num(); ++i)
    {
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = Attributes[i];
        Modifier.ModifierOp = EGameplayModOp::Additive;
        //Modifier.ModifierMagnitude = FScalableFloat(0.0f);  // Placeholder
        
        FSetByCallerFloat   Caller;
        Caller.DataTag = FGameplayTag::RequestGameplayTag(TagNames[i]);
        
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Caller);

        //Tag Requirements 설정 하고자 한다면 
        // Modifier.SourceTags
        // Modifier.TargetTags


        // 해당 모디파이어를 이펙트에 적용 
        Modifiers.Add(Modifier);
    }

}

