// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "AttributeSet.h"
#include "PlayerSkillAttributeSet.generated.h"

// [Class] UPlayerSkillAttributeSet
// Description: 스킬 업그레이드 들이 저장되는 구역입니다.
// Usage: 게임 시작 시 초기화되며, 퀘스트 액터 및 UI와 연결됩니다.
UCLASS()
class PROJECTQUANTUMVERGE_API UPlayerSkillAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
protected:
	// 투사체 개수,  데미지배율, 데미지플랫보너스, 투사체범위, 관통추가, 체인추가
	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedProjectileCount;

	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedDamageMultiplier;

	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedFlatDamageBonus;

	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedProjectileRadius;

	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedPierceCount;

	UPROPERTY(BlueprintReadOnly, Category = "Skills", meta = (AlloPrivateAccess = "true"))
	FGameplayAttributeData AddedChainCount;

public:
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedProjectileCount);
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedDamageMultiplier);
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedFlatDamageBonus);
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedProjectileRadius);
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedPierceCount);
	ATTRIBUTE_ACCESSORS(UPlayerSkillAttributeSet, AddedChainCount);
	
};
