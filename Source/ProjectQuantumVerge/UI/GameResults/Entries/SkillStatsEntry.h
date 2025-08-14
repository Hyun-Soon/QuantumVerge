// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "SkillStatsEntry.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTQUANTUMVERGE_API USkillStatsEntry : public UObject
{
	GENERATED_BODY()
	
	
public:
    // 스킬 아이콘 (UI에서 표시) 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UTexture2D* SkillIcon;

    // 스킬 이름 (UI에서 표시) 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    FText SkillName;

    // 사용 횟수 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    int32 ActivationCount;

    // 적중 횟수 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    int32 InflictCount;

    // 총 데미지 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    float TotalDamage;

    // DPS 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    float DPS;

    // 업그레이드 개수 요약 
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    TMap<ESkillUpgradeType, int32> UpgradeSummary;
};

