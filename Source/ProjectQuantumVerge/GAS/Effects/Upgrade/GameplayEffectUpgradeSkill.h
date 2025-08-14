// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayEffectUpgradeSkill.h
// Description: 스킬 성장시스템의 중추. 스킬 업그레이드를 기록하는 이펙트 (기록된 내용은 플레이어의 ASC 에 남아있다)
// Author: 현승학
// Date: 2025-07-28
// Related: QuestManager.h, QuestDataAsset
#pragma once

#include "GameInfo.h"
#include "GAS/Effects/GameplayEffectBase.h"
#include "AttributeSets/PlayerSkillAttributeSet.h"
#include "GameplayEffectUpgradeSkill.generated.h"

// [Class] UGameplayEffectUpgradeSkill
// Description: 케릭터의 레벨업 보상 중 기존 스킬의 업그레이드를 선택할 때 수행하는 이펙트입니다
// Usage: 플레이어의 스킬 매니저의 ApplyUpgrade 로 부터 이 이펙트가 생성됩니다. 
// 따라서 레벨업 시 랜덤으로 생성할 UI 선택지는 ApplyUpgrade 로 연결할 수 있게끔 해야 합니다. 
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectUpgradeSkill : public UGameplayEffectBase
{
	GENERATED_BODY()
	
public:
	UGameplayEffectUpgradeSkill();

};
