// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "GameplayEffectDebuffDot.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDebuffDot : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
	UGameplayEffectDebuffDot()
	{
        // 효과 지속 타입을 설정.
        // Instant : 즉시 적용되고 끝남.(데미지에서 주로 사용)
        // HasDuration : 일정 시간 지속.(버프 등)
        // Infinite : 무한 지속(패시브 버프 등)
        DurationPolicy = EGameplayEffectDurationType::HasDuration;

        // 피해량 반영을 위한 Modifier 생성 및 설정
        FGameplayModifierInfo Modifier;
        Modifier.Attribute = UBaseAttributeSet::GetHPAttribute();    // 계산할 대상 어트리뷰트 -> 멤버 HP
        Modifier.ModifierOp = EGameplayModOp::Additive;                 // 계산방식 : 단순 가산식

        // SetByCallerFloat 구조체 생성
        FSetByCallerFloat DamageCaller;
        FGameplayTag    DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
        DamageCaller.DataTag = DamageTag;
        Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(DamageCaller);
        Modifiers.Add(Modifier);


        // 지속 시간을 지정한다. HasDuration일 때만 사용된다.
        // 지속시간은 고정이 아닌 가변적인 데이터로 처리할 수 있어야 한다.
        FSetByCallerFloat	DurcationCaller;
        DurcationCaller.DataTag = FGameplayTag::RequestGameplayTag(TEXT("Data.Duration"));
        DurationMagnitude = FGameplayEffectModifierMagnitude(DurcationCaller);

        //1초마다 한번씩 발동
        Period = FScalableFloat(1.f);

        // Dot 태그 부여.
        CachedGrantedTags.AddTag(FGameplayTag::RequestGameplayTag(TEXT("State.Dot")));
	}
};
