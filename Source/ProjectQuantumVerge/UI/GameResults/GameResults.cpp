// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameResults/GameResults.h"
#include "UI/GameResults/ListViewSkillStats.h"
#include "UI/GameResults/Entries/SkillStatsEntry.h"

#include "GameplaySystem/CombatStatsSubsystem.h"
#include "GameplaySystem/LevelTransitionManager.h"

#include "FXManagerSubsystem.h"

UGameResults::UGameResults(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	mWidgetName = TEXT("GameResults");

}

void UGameResults::NativeOnInitialized()
{
	Super::NativeOnInitialized();

//	mResultBoard = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("mCenterTextArea")));

	//mCenterTextArea = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("TxtCompletionType")));
	//mDescriptionArea = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("DescriptionArea")));

	//mTxtCompletion = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtDescription")));
	//mTxtDescription = Cast<UTextBlock>(GetWidgetFromName(TEXT("mCenterTextArea")));
	
	mBtnMain->OnClicked.AddDynamic(this, &UGameResults::BtnMainOnClicked);
}

void UGameResults::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UGameResults::BtnMainOnClicked()
{
	UWorld* World = GetWorld();
	if (World)
	{
		// 메인 메뉴로 돌아가기
		FName MainMenuLevelName = TEXT("LevelMainMenu"); 
		UGameplayStatics::OpenLevel(World, MainMenuLevelName);
	}

}

void UGameResults::StartGameResults()
{
	SetVisibility(ESlateVisibility::Visible);

	// 게임종료 문구 등장 효과음 재생
	if (!mEndMessagePopSFX.IsNull())
	{
		if (GetWorld())
		{
			UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
			if (!FXManager)
				return;

			FXManager->Play2DSound(GetWorld(), mEndMessagePopSFX);
		}
	}

	UUMGSequencePlayer* SequencePlayer = PlayAnimation(FadeIn);
	
	if (SequencePlayer)
	{
		SequencePlayer->OnSequenceFinishedPlaying().AddLambda([this](UUMGSequencePlayer& Player)
			{
				OnFadeInFinished();
			});
	}



}

void UGameResults::OnFadeInFinished()
{
	
	// 케릭터 이동 시키고 pause 해제 (tick 좀 다시 쓰기 위해)
	if(ACharacter* Char = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0))
	{
		
		// 1. 캐릭터를 안전한 위치로 이동
		// 메타 공간 (X=500.000000,Y=-890.000000,Z=-6543.640770)
		FVector SafeLocation = FVector(500.0f, -890.f, -6543.640770f);
		Char->SetActorLocation(SafeLocation);

		// 2. Pause 해제
		UGameplayStatics::SetGamePaused(GetWorld(), false);
	}

	PlayCenterTextImpact();
}

void UGameResults::PlayCenterTextImpact()
{
	if (!mTxtCompletion) return;

	mTxtCompletion->SetVisibility(ESlateVisibility::HitTestInvisible);

	const float Duration = 0.6f;
	const float TickRate = 0.01f;
	const int32 FrameCount = Duration / TickRate;

	for (int32 i = 0; i <= FrameCount; ++i)
	{
		FTimerHandle TempHandle;
		GetWorld()->GetTimerManager().SetTimer(TempHandle, [this, i, FrameCount]()
			{
				float Alpha = static_cast<float>(i) / FrameCount;

				// Scale 튀는 애니메이션
				float Scale = FAnimMathUtility::EaseOutBack(Alpha);
				mTxtCompletion->SetRenderScale(FVector2D(Scale, Scale));

				// 색상 번쩍이기 (White → Yellow → 안정화)
				FLinearColor StartColor = FLinearColor::White;
				FLinearColor EndColor = FLinearColor(1.0f, 0.85f, 0.2f);
				FLinearColor FinalColor = FMath::Lerp(StartColor, EndColor, Alpha);
				mTxtCompletion->SetColorAndOpacity(FinalColor);

				// Opacity 점진적 등장
				mTxtCompletion->SetRenderOpacity(Alpha);
			}, i * TickRate, false);
	}

	// STEP 2 호출 예약
	FTimerHandle NextStepHandle;
	GetWorld()->GetTimerManager().SetTimer(NextStepHandle, [this]()
		{
			PlayDescriptionImpact(); // STEP 2로 이동
		}, Duration + 0.1f, false);
}

void UGameResults::PlayDescriptionImpact()
{
	if (!mDescriptionArea) return;

	mDescriptionArea->SetVisibility(ESlateVisibility::HitTestInvisible);

	const float Duration = 1.0f;
	const float TickRate = 0.01f;
	const int32 FrameCount = Duration / TickRate;

	// 캔버스 슬롯 가져오기
	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(mDescriptionArea->Slot))
	{
		for (int32 i = 0; i <= FrameCount; ++i)
		{
			FTimerHandle TempHandle;
			GetWorld()->GetTimerManager().SetTimer(TempHandle, [CanvasSlot, i, FrameCount]()
				{
					float t = static_cast<float>(i) / FrameCount;

					// X 크기를 EaseOut 형태로 변화
					float Width = FAnimMathUtility::EaseOut(t, 2.0f) * 910.0f;
					FVector2D NewSize = FVector2D(Width, CanvasSlot->GetSize().Y);
					CanvasSlot->SetSize(NewSize);

				}, i * TickRate, false);
		}
	}
	
	// 탈출메시지 등장 SFX -> 1.0초
	if (!mEndMessagePopSFX.IsNull())
	{
		if (GetWorld())
		{
			UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
			if (!FXManager)
				return;

			FXManager->Play2DSound(GetWorld(), mEndMessagePopSFX);
		}
	}

	// STEP 3 & 4 예약 (3초 대기 후)
	FTimerHandle TransitionHandle;
	GetWorld()->GetTimerManager().SetTimer(TransitionHandle, [this]()
		{
			PlayFinalTransition(); // STEP 3 & 4
		}, Duration + 3.0f, false);
}

void UGameResults::PlayFinalTransition()
{
	const float Duration = 0.5f;
	const float TickRate = 0.01f;
	const int32 FrameCount = Duration / TickRate;

	// STEP 3: mCenterTextArea Fade Out
	for (int32 i = 0; i <= FrameCount; ++i)
	{
		FTimerHandle FadeOutHandle;
		GetWorld()->GetTimerManager().SetTimer(FadeOutHandle, [this, i, FrameCount]()
			{
				float Alpha = 1.0f - static_cast<float>(i) / FrameCount;
				if (mCenterTextArea)
					mCenterTextArea->SetRenderOpacity(Alpha);
			}, i * TickRate, false);
	}

	// STEP 4: mResultBoard Fade In
	if (mResultBoard)
	{
		// 스코어보드 데이터 출력 준비
		RefreshSkillStatsList();

		// 페이드 인
		mResultBoard->SetVisibility(ESlateVisibility::Visible);
		for (int32 i = 0; i <= FrameCount; ++i)
		{
			FTimerHandle FadeInHandle;
			GetWorld()->GetTimerManager().SetTimer(FadeInHandle, [this, i, FrameCount]()
				{
					float Alpha = static_cast<float>(i) / FrameCount;
					mResultBoard->SetRenderOpacity(Alpha);
				}, i * TickRate, false);
		}
	}

	// 스코어보드 등장
	if (!mScoreBoardFadeInSFX.IsNull())
	{
		if (GetWorld())
		{
			UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
			if (!FXManager)
				return;

			FXManager->Play2DSound(GetWorld(), mScoreBoardFadeInSFX);
		}
	}
}

void UGameResults::RefreshSkillStatsList()
{
	// 리스트뷰 바인딩안되어있으면 리턴
	if (!mListViewCombatStat) 
		return;

	mListViewCombatStat->ClearListItems();

	// 통계 서브시스템 연결
	UCombatStatsSubsystem* StatSys = GetGameInstance()->GetSubsystem<UCombatStatsSubsystem>();
	if (!StatSys) 
		return;

	// 전투 시간 획득 (트랜지션매니저)
	ULevelTransitionManager* TransitionManager = ULevelTransitionManager::GetLevelTransitionManager(GetWorld());
	float TotalElapsedTime, TotalRatio;
	TransitionManager->GetElapsedTime(TotalElapsedTime, TotalRatio);

	auto DisplayData = StatSys->GetSortedStatEntriesByDamage();

	// 통계 데이터를 리스트엔트리로 전달
	for (const auto& Stat : DisplayData)
	{
		USkillStatsEntry* Item = NewObject<USkillStatsEntry>(this);
		Item->SkillName = Stat.SkillName;
		Item->SkillIcon = Stat.SkillIcon;
		Item->ActivationCount = Stat.ActivationCount;
		Item->InflictCount = Stat.InflictCount; // ← 누락됐던 값 채우기
		Item->TotalDamage = Stat.TotalDamage;
		Item->DPS = (TotalElapsedTime > 0.f) ? (Stat.TotalDamage / TotalElapsedTime) : 0.f;
		Item->UpgradeSummary = Stat.UpgradeSummary;

		// TODO: 스킬 아이콘 매핑
		// Item->SkillIcon = SkillIconMap.FindRef(Stat.SkillName);

		mListViewCombatStat->AddItem(Item);
	}
}
