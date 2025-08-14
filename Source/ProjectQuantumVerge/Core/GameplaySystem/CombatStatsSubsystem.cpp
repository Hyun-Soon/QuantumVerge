// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplaySystem/CombatStatsSubsystem.h"
#include "SkillManagerComponent.h"
#include "PlayerCharacter.h"
#include "SkillManagerComponent.h"

void UCombatStatsSubsystem::Deinitialize()
{
	// 통계 초기화
}

void UCombatStatsSubsystem::UpdateCombatStat(const FGameplayTag& SkillTag, int32 ActiveCount, float DamageDelta, const TMap<ESkillUpgradeType, int32>* UpgradeDelta, int32 InflictCount)
{
	
	TMap<ESkillUpgradeType, int32> FinalUpgradeDelta;

	// 건네 온게 있으면 그 값 사용
	if (UpgradeDelta)
	{
		FinalUpgradeDelta = *UpgradeDelta;
	}
	else
	{
		// 건네온 게 없으면 기본값으로 초기화
		for (ESkillUpgradeType Type : TEnumRange<ESkillUpgradeType>())
		{
			FinalUpgradeDelta.Add(Type, 0);
		}
	}


	// 기존 키가 있는지 확인
	FSkillCombatStatEntry* ExistingEntry = mSkillCombatStats.Find(SkillTag);
	if (ExistingEntry)
	{
		ExistingEntry->ActivationCount+= ActiveCount;
		ExistingEntry->InflictCount += InflictCount;
		ExistingEntry->TotalDamageInflict += DamageDelta;

		for (const auto& Pair : FinalUpgradeDelta)
		{
			ExistingEntry->UpgradeSum.FindOrAdd(Pair.Key) += Pair.Value;
		}
	}
	else
	{
		FSkillCombatStatEntry NewEntry;
		//NewEntry.SkillRef = InSkillData;
		NewEntry.ActivationCount = ActiveCount;
		NewEntry.InflictCount = InflictCount;
		NewEntry.TotalDamageInflict = DamageDelta;
		// 신규 추가 시도
		NewEntry.UpgradeSum = FinalUpgradeDelta;

		mSkillCombatStats.Add(SkillTag, NewEntry);

	}
}

TArray<FSkillStatDisplayEntry> UCombatStatsSubsystem::BuildDisplayStatEntries()
{
	TArray<FSkillStatDisplayEntry> DisplayArray;

	APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	USkillManagerComponent* SkillManager = Player ? Player->GetSkillManagerComponent() : nullptr;

	for (const auto& Pair : mSkillCombatStats)
	{
		const FGameplayTag& Tag = Pair.Key;
		const FSkillCombatStatEntry& Stat = Pair.Value;

		FSkillStatDisplayEntry Display;
		Display.SkillTag = Tag;
		Display.ActivationCount = Stat.ActivationCount;
		Display.InflictCount= Stat.InflictCount;
		Display.TotalDamage = Stat.TotalDamageInflict;
		Display.UpgradeSummary = Stat.UpgradeSum;

		// 태그로 로 데이터 얻기 (캐시된 db에서)
		if (SkillManager)
		{
			if (SkillManager->IsCacheEmpty()) // 또는 mCachedSkillMap.Num() == 0
			{
				SkillManager->RefreshSkillCache();
			}

			if (UPlayerSkillData* SkillData = SkillManager->FindSkillInCache(Tag))
			{
				Display.SkillName = FText::FromString(SkillData->SkillDisplayName);
				Display.SkillIcon = SkillData->SkillIcon;
			}
		}

		DisplayArray.Add(Display);
	}

	return DisplayArray;
}

TArray<FSkillStatDisplayEntry> UCombatStatsSubsystem::GetDisplayStatEntries()
{
	return BuildDisplayStatEntries();
}

TArray<FSkillStatDisplayEntry> UCombatStatsSubsystem::GetSortedStatEntriesByDamage()
{
	TArray<FSkillStatDisplayEntry> DisplayArray = BuildDisplayStatEntries();

	DisplayArray.Sort([](const FSkillStatDisplayEntry& A, const FSkillStatDisplayEntry& B)
		{
			return A.TotalDamage > B.TotalDamage;
		});

	return DisplayArray;
}
