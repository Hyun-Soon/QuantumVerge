// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayEffectDamageElectric.h
// Description: 번개  속성 피해를 일으키는 이펙트
// Author: 현승학
// Date: 2025-07-16
// Related: BaseAttributeSet.h, GameplayEffectBase.h
#pragma once

#include "GAS/Effects/GameplayEffectBase.h"
#include "AttributeSets/BaseAttributeSet.h"
#include "GameplayEffectDamageElectric.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectDamageElectric : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
	UGameplayEffectDamageElectric()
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
	FGameplayTag    DamageTag = TAG("Data.Damage");
	CallerFloat.DataTag = DamageTag;

	//FSetByCallerFloat CallerFloat;
	//CallerFloat.DataTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));

	// ModifierMagnitude를 생성자 방식으로 초기화
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(CallerFloat);

	Modifiers.Add(Modifier);

	}

};
