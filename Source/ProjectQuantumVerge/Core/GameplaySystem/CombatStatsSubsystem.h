// Fill out your copyright notice in the Description page of Project Settings.
// Filename: CombatStatsContainer.h
// Description: 전투 이벤트를 기록화하는 데이터 집합 클래스
// Author: 현승학
// Date: 2025-08-02
// Related: 

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "CombatStatsSubsystem.generated.h"

USTRUCT()
struct FSkillCombatStatEntry
{
	GENERATED_BODY();

	//UPROPERTY()
	//UPlayerSkillData*								SkillRef;

	UPROPERTY()
	int32													ActivationCount = 0;

	UPROPERTY()
	int32													InflictCount = 0;

	UPROPERTY()
	float													TotalDamageInflict = 0.0f;

	UPROPERTY()
	TMap<ESkillUpgradeType, int32>		UpgradeSum;
	
};

// 출력용 구조
USTRUCT(BlueprintType)
struct FSkillStatDisplayEntry
{
	GENERATED_BODY();

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag	SkillTag;

	UPROPERTY(BlueprintReadOnly)
	FText SkillName;

	UPROPERTY(BlueprintReadOnly)
	UTexture2D* SkillIcon;

	UPROPERTY(BlueprintReadOnly)
	int32 ActivationCount;

	UPROPERTY(BlueprintReadOnly)
	int32 InflictCount;

	UPROPERTY(BlueprintReadOnly)
	float TotalDamage;

	UPROPERTY(BlueprintReadOnly)
	TMap<ESkillUpgradeType, int32> UpgradeSummary;
};

// [Class] UCombatStatsContainer
// Description: 전투 통계를 내기 위한 클래스
// Usage: Ability 발동, Skill Hit (GE) 등에서 자료를 수집하여 컨테이너에 저장합니다
UCLASS()
class PROJECTQUANTUMVERGE_API UCombatStatsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
private:
	UPROPERTY()
	//TMap<UPlayerSkillData*, FSkillCombatStatEntry>		mSkillCombatStats;
	TMap<FGameplayTag,  FSkillCombatStatEntry>		mSkillCombatStats;


public:
	virtual void Deinitialize() override;

public:
	// 통계 데이터 주입
	void UpdateCombatStat(const FGameplayTag& SkillTag, int32 ActiveCount, float DamageDelta = 0.0f, const TMap<ESkillUpgradeType, int32>* UpgradeDelta = nullptr, int32 InflictCount = 1);

	// 기록된 데이터로 UI 용 출력물 만들기
	TArray<FSkillStatDisplayEntry> BuildDisplayStatEntries();

	// 정렬 없이 반환받기
	TArray<FSkillStatDisplayEntry> GetDisplayStatEntries();

	// 데미지로 정렬된 전체 데이터 가져오기
	TArray<FSkillStatDisplayEntry> GetSortedStatEntriesByDamage();

};
