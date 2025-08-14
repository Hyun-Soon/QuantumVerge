// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerAttributeSet.h"
#include "PlayerCharacter.h"
#include "SkillManagerComponent.h"
#include "WidgetManager.h"
#include "HUD/GameplayHUD.h"

#include "LevelTransitionManager.h"

UPlayerAttributeSet::UPlayerAttributeSet()
{

}

void UPlayerAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	

	if (ULevelTransitionManager* TransitionManager = ULevelTransitionManager::GetLevelTransitionManager(GetWorld()))
	{
		const EGameCompletionType GameCompletionType = TransitionManager->GetLevelCompletion();

		// 게임종료 시점에는 레벨업 처리 안하도록 방지
		switch (GameCompletionType)
		{
		case EGameCompletionType::InProgress:
			OnPlayerLevelUp(Data);
			break;
		case EGameCompletionType::Completed:
		case EGameCompletionType::Failed:
			break;
		}
	}
}

void UPlayerAttributeSet::OnPlayerLevelUp(const FGameplayEffectModCallbackData& Data)
{
	// 설계상 이곳은 플레이어만 들어옴. 그래도 검사
	if (APlayerCharacter* CustomPlayer = Cast<APlayerCharacter>(Data.Target.GetOwnerActor()))
	{

		// =========================
		// >>> 레벨 업 시, 수행 할 로직
		// =========================

			// 레벨업을 했는지 검사
		if (Data.EvaluatedData.Attribute == GetLevelAttribute())
		{
			// 업그레이드 선택지 3개 만들기
			TArray<FSkillUpgradeOption> GeneratedUpgradeSelections = CustomPlayer->GetSkillManagerComponent()->CreateUpgradeOptions(3);

			// 만든 업그레이드 선택지를 UI 로 출력하라고 보내기
			// UI -> ShowRewardSelection (GeneratedLevelupRewards)
			if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
			{
				// 0.8f 지연 호출
				FTimerHandle	DelayedUpgradePanelHandle;
				FTimerDelegate		TimerCallBack;
				TimerCallBack.BindLambda([HUD, GeneratedUpgradeSelections]()
					{
						HUD->LaunchSkillUpgradePanel(GeneratedUpgradeSelections);
					});

				GetWorld()->GetTimerManager().SetTimer(DelayedUpgradePanelHandle, TimerCallBack, 0.8f, false);
			}
		}
	}
}
