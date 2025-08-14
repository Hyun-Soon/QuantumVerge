// Fill out your copyright notice in the Description page of Project Settings.
// Filename: ListViewSkillStats.h
// Description: 스킬의 통계를 출력할 리스트 뷰
// Author: 현승학
// Date: 2025-08-03
// Related: QuestManager.h, QuestDataAsset

#pragma once

#include "UI/UserWidgetBase.h"
#include "SkillStatsEntry.h"
#include "ListViewSkillStats.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UListViewSkillStats : public UUserWidgetBase, public IUserObjectListEntry
{
	GENERATED_BODY()
	
public:
    UPROPERTY(meta = (BindWidget))
    UImage*              mImgSkillIcon;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtSkillName;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtActivationCount;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtInflictCount;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtDamageInflict;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtDPS;

    // 업그레이드 구역
    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradeAddProjectile;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradeAddChain;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradeAddRadius;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradeAddPierce;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradeFlatDmg;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         UpgradePerDmg;

    // 디테일링 :: 단위 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtActivationCountUnit;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtInflictCountUnit;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtDamageUnit;

    UPROPERTY(meta = (BindWidget))
    UTextBlock*         mTxtDPSUnit;
    //UPROPERTY(meta = (BindWidget))
    //UHorizontalBox*  mHorizontalUpgrades;

protected:
    virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override
    {
        if (USkillStatsEntry* Data = Cast<USkillStatsEntry>(ListItemObject))
        {
            FText Unit;
            
            mImgSkillIcon->SetBrushFromTexture(Data->SkillIcon);

            mTxtSkillName->SetText(Data->SkillName);

            mTxtActivationCount->SetText(FUITextConverter::ConvertFloatToFormattedText(Data->ActivationCount, Unit));
            mTxtActivationCountUnit->SetText(Unit);

            mTxtInflictCount->SetText(FUITextConverter::ConvertFloatToFormattedText(Data->InflictCount, Unit));
            mTxtInflictCountUnit->SetText(Unit);

            mTxtDamageInflict->SetText(FUITextConverter::ConvertFloatToFormattedText(Data->TotalDamage, Unit));
            mTxtDamageUnit->SetText(Unit);

            mTxtDPS->SetText(FUITextConverter::ConvertFloatToFormattedText(Data->DPS, Unit));
            mTxtDPSUnit->SetText(Unit);
            // 업그레이드 출력
            //mHorizontalUpgrades->ClearChildren();
            //for (const auto& Pair : Data->UpgradeSummary)
            //{
            //    // 아이콘 + 개수 위젯 생성 후 추가
            //}

            UpgradeAddProjectile->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::AddProjectile)));
            UpgradeAddChain->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::AddChainCount)));
            UpgradeAddRadius->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::ExpandRadius)));
            UpgradeAddPierce->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::AddPierceCount)));
            UpgradeFlatDmg->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::Damageflat)));
            UpgradePerDmg->SetText(FText::AsNumber(Data->UpgradeSummary.FindRef(ESkillUpgradeType::DamagePercent)));
        }
    }
};
