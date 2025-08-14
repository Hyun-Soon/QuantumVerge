// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayHUD.h"
#include "HUD/FloatingCombatText.h"
#include "HUD/FLoatingHPBar.h"
#include "UpgradeSkillSelectionPanel.h"
#include "UI/GameResults/GameResults.h"
#include "WidgetManager.h"

#include "PlayerAttributeSet.h"
#include "PlayerCharacter.h"

#include "CExpCalculator.h"
#include "Utilities/AnimMathUtility.h"
#include "FXManagerSubsystem.h"

#include "LevelTransitionManager.h"

UGameplayHUD::UGameplayHUD(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	mWidgetName = TEXT("GameplayHUD");

	static ConstructorHelpers::FObjectFinder<USoundBase>	UpgradePanelPopSFX(TEXT("/Script/Engine.SoundWave'/Game/Sounds/sfx/coin-upaif-14631.coin-upaif-14631'"));
	if(UpgradePanelPopSFX.Succeeded())
		mUpgradePanelOpenSFX = UpgradePanelPopSFX.Object;



}

void UGameplayHUD::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	//UI 내 요소들 주소가져오기

	// Player Attributes
	{
		// HP
		mPrgPlayerHP = Cast<UProgressBar>(GetWidgetFromName(TEXT("PlayerHPBar")));
		mTxtPlayerHP = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtPlayerHP")));
		// XP
		mPrgPlayerXP = Cast<UProgressBar>(GetWidgetFromName(TEXT("PlayerXPBar")));
		// Level
		mTxtLevel = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtLevel")));
		// Neutra Stacks
		mTxtTempNeutra = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtGettingResource")));;
		mNeutraTempSlot = Cast<UHorizontalBox>(GetWidgetFromName(TEXT("BoxDistribution_1")));;
		// Neutra Actual Value
		mTxtBaseNeutra = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtCurrentResource")));;
	}

	//Dynamic ScreenSpace Widget Area
	mDynamicWidgetContainer = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("DynamicScreenContainer")));

	// Transition Infomations
	mPrgTransitionTimer = Cast<UProgressBar>(GetWidgetFromName(TEXT("TransitionTimer")));
	mTxtTransitionTimerTitle = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtTransition")));

	mOptionBox = Cast<USizeBox>(GetWidgetFromName(TEXT("OptionBox")));
	mOption = Cast<UUserWidget>(GetWidgetFromName(TEXT("UIOptionsWidget")));
	mOption->SetIsFocusable(true);
	mOptionBackground = Cast<UImage>(GetWidgetFromName(TEXT("OptionBackground")));
	
	// =========================
	// >>> 스킬 슬롯 초기화 로직
	// =========================
	for (int32 i = 0; i < 5; i++)
	{
		//프로그레션 바 등록
		FString WidgetName = FString::Printf(TEXT("SkillCDBar_%d"), i);
		const FName& NameRef = FName(*WidgetName);
		mPrgSkillCDs.Add(Cast<UProgressBar>(GetWidgetFromName(NameRef)));
		
		//스킬 이미지 등록
		WidgetName = FString::Printf(TEXT("SkillIcon_%d"), i);
		mSkillIcons.Add(Cast<UImage>(GetWidgetFromName(FName(*WidgetName))));

		//스킬등급 구역 등록
		WidgetName = FString::Printf(TEXT("Upgradeslot_%d"), i);
		mUpgradeArea.Add(Cast<UCanvasPanel>(GetWidgetFromName(FName(*WidgetName))));
			
		//스킬등급 텍스트 등록
		WidgetName = FString::Printf(TEXT("SkillUpgrade_%d"), i);
		mTxtUpgrades.Add(Cast<UTextBlock>(GetWidgetFromName(FName(*WidgetName))));


		if(mPrgSkillCDs[i])
			UE_LOG(LogTemp, Warning, TEXT("SkillCDBar_%d Found!  bound =  mPrgSkillCDs[%d]"),i , i);

		if (mSkillIcons[i])
			UE_LOG(LogTemp, Warning, TEXT("SkillIcon_%d Found!  bound =  mSkillIcons[%d]"), i, i);

		if (mUpgradeArea[i])
			UE_LOG(LogTemp, Warning, TEXT("Upgradeslot_%d Found!  bound =  mUpgradeArea[%d]"), i, i);

		if (mTxtUpgrades[i])
			UE_LOG(LogTemp, Warning, TEXT("SkillUpgrade_%d Found!  bound =  mTxtUpgrades[%d]"), i, i);
	}

	// Upgrade Panel 
	{
		mUpgradePanelArea = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("UpgradePanel")));

		// 각 업그레이드 패널 (3개)
		for (int32 i = 0; i < 3; ++i)
		{
			FString PanelName = FString::Printf(TEXT("SkillSelectionPanel_%d"), i);

			UUpgradeSkillSelectionPanel* UpgradePanel = Cast<UUpgradeSkillSelectionPanel>(GetWidgetFromName(FName(*PanelName)));

			mUpgradePanels.Add(UpgradePanel);
		}
	}

	// DevPanel Children
	{
	mDevPanel= Cast<UCanvasPanel>(GetWidgetFromName(TEXT("Canvas_Development")));;
	mDevPanel->SetVisibility(ESlateVisibility::Collapsed);

	mDevPhase = Cast<UTextBlock>(GetWidgetFromName(TEXT("devphase")));
	mDevPhaseElapsed = Cast<UTextBlock>(GetWidgetFromName(TEXT("devphaseelapsed")));
	mDevPhaseProgress = Cast<UTextBlock>(GetWidgetFromName(TEXT("devphaseprg")));
	mDevTotalElapsed = Cast<UTextBlock>(GetWidgetFromName(TEXT("devtotalelapsed")));
	mDevTotalProgress = Cast<UTextBlock>(GetWidgetFromName(TEXT("devtotalprg")));
	//mDevScheduledFullTime = Cast<UTextBlock>(GetWidgetFromName(TEXT("devscheduled")));
	mDevPoolProjectile = Cast<UTextBlock>(GetWidgetFromName(TEXT("devpoolprojectile")));;
	mDevPoolHPBar = Cast<UTextBlock>(GetWidgetFromName(TEXT("devpoolHPBar")));;
	mDevPoolFCT = Cast<UTextBlock>(GetWidgetFromName(TEXT("devpoolFCT")));;
	mDevPoolLootExp = Cast<UTextBlock>(GetWidgetFromName(TEXT("devpoolLootExp")));;
	mDevPoolLootNeutra = Cast<UTextBlock>(GetWidgetFromName(TEXT("devpoolLootNeutra")));;

	mDevSpawnPhase = Cast<UTextBlock>(GetWidgetFromName(TEXT("devphase_2")));;
	mDevSpawnPlans = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtEnemieInfos")));;

#if WITH_EDITOR
	mDevPanel->SetVisibility(ESlateVisibility::HitTestInvisible);
#endif
	}
}

void UGameplayHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
		
	// 게임이 중지된 경우 다음의 항목들의 애니메이션 재생 중지 
	bool bIsPaused = false; 
	if (GetWorld())
		bIsPaused = UGameplayStatics::IsGamePaused(GetWorld());

	// =================================
	// >>> 게임 중지에 중단되는 애니메이션
	// =================================
	if(!bIsPaused && !bGameFinished)
	{
		//레벨 업 애니메이션
		PlayLevelUpAnimation(InDeltaTime);

		//경험치 획득 애니메이션 
		PlayXPBarAnimation(InDeltaTime);

		//뉴트라 획득 애니메이션
		PlayNeutraAnimation(InDeltaTime);
	}
	// =================================
	// 게임 중지에 중단되는 애니메이션 <<< 
	// =================================
	

	if(!bGameFinished)
	{
	// 게임 중지와 상관없이 애니메이션을 재생할 녀석들 
	// 업그레이드 패널 애니메이션 
	//if (bPlayUpgradePanelAnim)
		PlayAnimationOnOpenUpgradePanel(InDeltaTime);
	}
}

void UGameplayHUD::LaunchSkillUpgradePanel(TArray<FSkillUpgradeOption> InOptions)
{
	if (ULevelTransitionManager* TransitionManager = ULevelTransitionManager::GetLevelTransitionManager(GetWorld()))
	{
		const EGameCompletionType GameCompletionType = TransitionManager->GetLevelCompletion();

		// 게임종료 시점에는 레벨업 처리 안하도록 방지
		switch (GameCompletionType)
		{
		case EGameCompletionType::InProgress:
			break;
		case EGameCompletionType::Completed:
		case EGameCompletionType::Failed:
			return;
		}
	}

	// 애니메이션 초기화
	mUpgradePanelElapsedTime = 0.f;
	bPlayUpgradePanelAnim = true;

	// 보이게 하기
	mUpgradePanelArea->SetVisibility(ESlateVisibility::Visible);

	// 게임을 중지시키기
	UGameplayStatics::SetGamePaused(GetWorld(), true);

	// 각 패널에 옵션 매칭하여 전달하기 
	int32 UICount = mUpgradePanels.Num();
	int32 OptionCount = InOptions.Num();

	int32 NeededUICount = FMath::Min(UICount, OptionCount);

	for (int32 i = 0; i < NeededUICount; ++i)
	{
		mUpgradePanels[i]->SetSelectionInfo(InOptions[i]);
	}

	// 안나와야 할 UI 
	if (UICount > OptionCount)
	{
		for (int32 i = OptionCount; i < UICount; ++i)
		{
			mUpgradePanels[i]->SetVisibility(ESlateVisibility::Collapsed);
		}
	}


	// SFX 재생

	if (mUpgradePanelOpenSFX)
	{
		UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
		if (!FXManager)
			return;

		FXManager->Play2DSound(GetWorld(), mUpgradePanelOpenSFX);
	}

}

void UGameplayHUD::PostSkillUpgrade(ERewardType Result)
{
	mUpgradePanelArea->SetVisibility(ESlateVisibility::Collapsed);

	// 게임을 재개시키기
	UGameplayStatics::SetGamePaused(GetWorld(), false);
}

// 비틀고 확장하여 띄우기
void UGameplayHUD::PlayAnimationOnOpenUpgradePanel(float DeltaTime)
{
	if (!bPlayUpgradePanelAnim)
	{	
		FWidgetTransform DefaultTransform;
		if (mUpgradePanelArea->GetRenderTransform() != DefaultTransform)
			mUpgradePanelArea->SetRenderTransform(DefaultTransform);
		
		return;
	}

	mUpgradePanelElapsedTime += DeltaTime;

	float NormalizedTime = FMath::Clamp(mUpgradePanelElapsedTime / mUpgradePanelPlayTime, 0.0f, 1.0f);

	// 스케일 애니메이션
	float ScaleFactor = FAnimMathUtility::OvershootWithPeak(NormalizedTime);
	FVector2D ScaleVec(ScaleFactor, ScaleFactor);

	// 흔들림 비틀기 애니메이션
	FRotator DistortRot = FAnimMathUtility::GetDistortionRotation(mUpgradePanelElapsedTime);

	// 오버슛 으로 커지기
	FVector2D Scale = ScaleVec;								 

	// 찌그러짐 -> 노이즈 느낌
	float ShearX = FMath::Sin(mUpgradePanelElapsedTime * 40.0f) * 10.0f;
	float ShearY = FMath::Cos(mUpgradePanelElapsedTime * 35.0f) * 10.0f;
	//FVector2D ShearVector(ShearX, ShearY);

	// 비틀림 각도
	float Angle = FMath::PerlinNoise1D(mUpgradePanelElapsedTime * 5.0f) * 15.0f;						
	
	// 흔들림 보강
	/*float ShakeX = FMath::Sin(mUpgradePanelElapsedTime * 60.0f) * 5.0f;
	float ShakeY = FMath::Cos(mUpgradePanelElapsedTime * 55.0f) * 5.0f*/;
	float ShakeIntensity = (NormalizedTime < 0.5f) ? 8.0f : 5.0f;
	float ShakeX = FMath::Sin(mUpgradePanelElapsedTime * 60.0f) * ShakeIntensity;
	float ShakeY = FMath::Cos(mUpgradePanelElapsedTime * 55.0f) * ShakeIntensity;

	FVector2D Translation(ShakeX, ShakeY);

	if (NormalizedTime > 0.9f)
		Angle += 5.0f; // 마무리 시 시각적으로 각도 고정

	float ShearMultiplier = FMath::InterpEaseOut(1.0f, 0.0f, NormalizedTime, 2.0f);
	FVector2D ShearVector(ShearX * ShearMultiplier, ShearY * ShearMultiplier);

	FWidgetTransform FinalTransform(Translation, Scale, ShearVector, Angle);
	
	mUpgradePanelArea->SetRenderTransform(FinalTransform);
	

	// 애니메이션 종료
	if (mUpgradePanelElapsedTime > mUpgradePanelPlayTime)
		bPlayUpgradePanelAnim = false;

}

void UGameplayHUD::OnSkillUpgraded(int32 SlotIndex, int32 TotalUpgradeCount)
{
	if (mTxtUpgrades[SlotIndex])
	{
		
		mTxtUpgrades[SlotIndex]->SetText(FText::AsNumber(TotalUpgradeCount));
	}
}

bool UGameplayHUD::SetSkillSlotUI(UPlayerSkillData* SkillData, int32 Index)
{
	if (!mPrgSkillCDs[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mPrgSkillCDs[%d] is not Exists!"), Index);
		return false;
	}
	if (!mSkillIcons[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mSkillIcons[%d] is not Exists!"), Index);
		return false;
	}
	if (!mUpgradeArea[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mUpgradeArea[%d] is not Exists!"), Index);
		return false;
	}
	if (!mTxtUpgrades[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mTxtUpgrades[%d] is not Exists!"), Index);
		return false;
	}
	
	// 쿨다운 바 초기화
	mPrgSkillCDs[Index]->SetPercent(0.0f);
	mPrgSkillCDs[Index]->SetVisibility(ESlateVisibility::HitTestInvisible);

	// 아이콘 초기화
	mSkillIcons[Index]->SetBrushFromTexture(SkillData->SkillIcon);
	if (SkillData->SkillIcon)
		mSkillIcons[Index]->SetVisibility(ESlateVisibility::HitTestInvisible);
	else
		mSkillIcons[Index]->SetVisibility(ESlateVisibility::Collapsed);

	// 업그레이드 표기 구역 초기화 (보이게 함)
	mUpgradeArea[Index]->SetVisibility(ESlateVisibility::HitTestInvisible);

	// 업그레이드 수치 초기화
	FString UpgradeText = FString::Printf(TEXT("%d"), 0);
	mTxtUpgrades[Index]->SetText(FText::FromString(UpgradeText));

	return true;
}

bool UGameplayHUD::HideSkillSlotUI(int32 Index)
{
	if (!mPrgSkillCDs[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mPrgSkillCDs[%d] is not Exists!"), Index);
		return false;
	}
	if (!mSkillIcons[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mSkillIcons[%d] is not Exists!"), Index);
		return false;
	}
	if (!mUpgradeArea[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mUpgradeArea[%d] is not Exists!"), Index);
		return false;
	}
	if (!mTxtUpgrades[Index])
	{
		UE_LOG(LogTemp, Warning, TEXT("mTxtUpgrades[%d] is not Exists!"), Index);
		return false;
	}

	// 쿨다운 바 초기화
	mPrgSkillCDs[Index]->SetPercent(0.0f);
	mPrgSkillCDs[Index]->SetVisibility(ESlateVisibility::Collapsed);

	// 아이콘 초기화
	mSkillIcons[Index]->SetBrushFromTexture(nullptr);
	mSkillIcons[Index]->SetVisibility(ESlateVisibility::Collapsed);

	// 업그레이드 표기 구역 초기화 (보이게 함)
	mUpgradeArea[Index]->SetVisibility(ESlateVisibility::Collapsed);

	// 업그레이드 수치 초기화
	FString UpgradeText = FString::Printf(TEXT("%d"), 0);
	mTxtUpgrades[Index]->SetText(FText::FromString(UpgradeText));

	return true;
}

// [Function] BindToAttribute
// Description: 
//		수동으로 호출하여 이 UI 와 GAS 가 상호작용할 델리게이트 바인딩을 실행합니다. 
//		호출 시점은 플레이어가 빙의된 이후 (플레이어의 BeginPlay() )로 설계합니다 
// Parameters:
//		- UAbilitySystemComponent* ASC: 플레이어의 GAS 컴포넌트 주소
void UGameplayHUD::BindToAttribute(UAbilitySystemComponent* ASC)
{
	// 예외 처리
	if (!ASC)
		return;

	//플레이어의 HP 어트리뷰트 변동 시 이 UI 관련한 델리게이트 바인딩
	ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetHPAttribute()).AddUObject(this, &UGameplayHUD::OnHealthChanged);

	//플레이어의 Level 어트리뷰트 변동 시 이 UI 관련한 델리게이트 바인딩
	ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetLevelAttribute()).AddUObject(this, &UGameplayHUD::OnLevelChanged);

	//플레이어의 Exp 어트리뷰트 변동 시 이 UI 관련한 델리게이트 바인딩
	ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetExpCurrentAttribute()).AddUObject(this, &UGameplayHUD::OnExpCurrentChanged);

	//플레이어의 Neutra 변동 시 이 UI 관련한 델리게이트 바인딩
	ASC->GetGameplayAttributeValueChangeDelegate(UPlayerAttributeSet::GetNeutraAttribute()).AddUObject(this, &UGameplayHUD::OnNeutraChanged);
}

// [Function] UpdatePlayerHP
// Description: 
//		플레이어HP 변동을 UI 에 반영합니다. GAS 델리게이트로부터 얻은 정보를 넘겨받아서 적용합니다
//		GAS 에서는 한 요소만 건네주므로 Max HP 반영을 위해 플레이어의 ASC 접근을 추가 수행합니다
// Parameters:
//		- float NewValue: 새로운 HP 값
void UGameplayHUD::UpdatePlayerHP(float NewValue)
{
	if (!mTxtPlayerHP || !mPrgPlayerHP)
		return;

	if( APlayerCharacter* PC = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()))
	{
		FString OutHP = FString::Printf(TEXT("HP %.0f/%.0f"), NewValue, PC->GetAttributeSet()->GetHPMax());
		mTxtPlayerHP->SetText(FText::FromString(OutHP));
		mPrgPlayerHP->SetPercent(NewValue / PC->GetAttributeSet()->GetHPMax());
	}
}

void UGameplayHUD::UpdatePlayerLevel(float NewLevel)
{
	if (!mTxtLevel)
		return;
	FString OutLevel = FString::Printf(TEXT("%.0f"), NewLevel);
	mTxtLevel->SetText(FText::FromString(OutLevel));
}

void UGameplayHUD::UpdatePlayerExpCurrent(float NewExp)
{
	if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()))
	{
		float CurrentLevel = PC->GetAttributeSet()->GetLevel();
		float OutPercent;
		
		// 현재 애니메이션 로직에서는 
		// 들어오는 NewExp 값이 이미 시간에 따라 보정되어 들어오기 때문에 그냥 그대로 넘겨줘도 됨.
		OutPercent = CExpCalculator::GetCurrentProgress(CurrentLevel, NewExp);

		mPrgPlayerXP->SetPercent(OutPercent);
	}
}

void UGameplayHUD::UpdateTransitionTimer(bool IsShow, float Percent, FLinearColor TimerColor, const FString& Title)
{
	if (!IsShow)
	{ 
		mPrgTransitionTimer->SetVisibility(ESlateVisibility::Collapsed);
		mTxtTransitionTimerTitle->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}
	mPrgTransitionTimer->SetVisibility(ESlateVisibility::HitTestInvisible);
	mTxtTransitionTimerTitle->SetVisibility(ESlateVisibility::HitTestInvisible);

	mPrgTransitionTimer->SetPercent(Percent);
	mPrgTransitionTimer->SetFillColorAndOpacity(TimerColor);
	mTxtTransitionTimerTitle->SetText(FText::FromString(Title));

	//UE_LOG(LogTemp, Warning, TEXT("Transition Timer Set to new"));
}

void UGameplayHUD::UpdateNeutraTemp(float NewNeutra)
{
	// 현재 애니메이션 로직에서는 
	// 들어오는 NewNeutra 값이 이미 애니메이션 함수에의해 애니메이션 적용되어  (0-1 결정된 값 곱해져서)
	// 그냥 그대로 넘겨줘도 됨.
	FString OutString = FString::Printf(TEXT("+ %0.0f"), NewNeutra);
	
	mTxtTempNeutra->SetText(FText::FromString(OutString));
}

void UGameplayHUD::UpdateNeutraBase(float NewNeutra)
{
	// 현재 애니메이션 로직에서는 
	// 들어오는 NewNeutra 값이 이미 애니메이션 함수에의해 애니메이션 적용되어  (0-1 결정된 값 곱해져서)
	// 그냥 그대로 넘겨줘도 됨.
	FString OutString = FString::Printf(TEXT("%0.0f"), NewNeutra);

	mTxtBaseNeutra->SetText(FText::FromString(OutString));
}

void UGameplayHUD::UpdateSkillProgress(float NewPercent, int32 SkillIndex)
{
	if (!mPrgSkillCDs[SkillIndex])
		return;
	
	mPrgSkillCDs[SkillIndex]->SetPercent(NewPercent);
	//UE_LOG(LogTemp, Warning, TEXT("UpdateSkill [%d] Progress! Percent = %0.3f%%"), SkillIndex, NewPercent);
}

// [Function] OnHealthChanged
	// Description: 
	//		GAS 어트리뷰트 값 변동에 호출되는 델리게이트 함수. HP 값이 바뀔 때 호출합니다
	// Parameters:
	//		- const FOnAttributeChangeData& Data: 해당 이벤트를 발동시킨 특정 어트리뷰트의 상세 데이터 
void UGameplayHUD::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	//UI 정보 업데이트
	UpdatePlayerHP(Data.NewValue);
}

void UGameplayHUD::OnLevelChanged(const FOnAttributeChangeData& Data)
{
	//UI 정보 업데이트
	//UpdatePlayerLevel(Data.NewValue);
	UpdatePlayerLevel(Data.NewValue);
	InitAnimateLevel(Data.OldValue, Data.NewValue);
}

void UGameplayHUD::OnExpCurrentChanged(const FOnAttributeChangeData& Data)
{
	//UI 정보 업데이트
	//	UpdatePlayerExpCurrent(Data.NewValue);

	//애니메이션을 재생하여 업데이트 -> 여길 거치면 bool 태그가 true 가 되며 
	// 틱에서 XP 바의 애니메이션이 재생 됨.
	InitAnimateXPProgress(Data.OldValue, Data.NewValue);

}

void UGameplayHUD::OnNeutraChanged(const FOnAttributeChangeData& Data)
{
	//UI 정보 업데이트
	//	UpdatePlayerExpCurrent(Data.NewValue);

	//애니메이션을 재생하여 업데이트 -> 여길 거치면 bool 태그가 true 가 되며 
	// 틱에서 Neutra의 획득 애니메이션이 재생 됨.
	InitAnimateNeutraProgress(Data.OldValue, Data.NewValue);

}

void UGameplayHUD::InitAnimateLevel(float OldValue, float NewValue)
{
	mLevelUpAnimElapsed = 0.0f;
	bIsLevelUpAnimating = true;

}

void UGameplayHUD::InitAnimateXPProgress(float OldValue, float NewValue)
{
	mXPAnimElapsed = 0.0f;
	//mXPAnimDuration = 1.33f;			// 재생할 애니메이션 길이
	
	//아직 애니메이션 재생 중이라면 마지막 프레임에 애니메이션 중이던  값을 시작으로 사용
	if (bIsNeutraStacking)
		mXPStartValue = mXPCurrentAnimatingValue;
	
	else
		mXPStartValue = OldValue;
	
	mXPTargetValue = NewValue;

	bIsXPAnimating = true;
}

void UGameplayHUD::InitAnimateNeutraProgress(float OldValue, float NewValue)
{
	mNeutraTempSlot->SetVisibility(ESlateVisibility::HitTestInvisible);

	mNeutraTempAnimElapsed = 0.0f;
	
	//쌓이는 애니메이션 재생중이 아니였다면 시작값을 초기화함 (초기화 안한경우 마지막 프레임에 재생되던 값임)
	if(!bIsNeutraStacking)
	{
		bIsNeutraStacking = true;
		mNeutraTempStartValue = 0.0f;
		mNeutraTempTargetValue = 0.0f;
	}

	float DeltaValue = NewValue - OldValue;
	mNeutraTempTargetValue += DeltaValue;
}

void UGameplayHUD::PlayLevelUpAnimation(float InDeltaTime)
{
	if (bIsLevelUpAnimating)
	{
		mLevelUpAnimElapsed += InDeltaTime;
		float Alpha = mLevelUpAnimElapsed / mLevelUpAnimDuration;
		float Strength = FAnimMathUtility::OvershootFlash(Alpha, 3.5f);

		mTxtLevel->SetRenderScale(FVector2D(Strength));

		if (Alpha >= 1.0f)
		{
			bIsLevelUpAnimating = false;

			mTxtLevel->SetRenderScale(FVector2D(1.0f));
		}
	}
}

void UGameplayHUD::PlayXPBarAnimation(float InDeltaTime)
{
	if (bIsXPAnimating)
	{
		float Progress;
		float AnimatedValue = GetAnimatedValueEaseOutExpo(
			Progress,
			mXPStartValue, 
			mXPTargetValue, 
			mXPAnimElapsed, 
			mXPAnimDuration, 
			InDeltaTime
		);

		// 실제 UI 에 업데이트
		UpdatePlayerExpCurrent(AnimatedValue);

		// 애니메이션 중간에 새로 먹더라도 현재 위치를 시작점으로 하여 툭 튀지 않고 부드럽게 처리해줌
		mXPCurrentAnimatingValue = AnimatedValue;

		if (Progress >= 1.0f)
			bIsXPAnimating = false;
	}
}

// [Function] PlayNeutraAnimation
// Description: 첫 번째 리소스 획득량 표시 구역에 애니메이션을 재생합니다 (EaseOutExpo 방식)
//  순서
//		1. 본래의 구역에 배정되기 전 임시 공간에 부드럽게 쌓이는 값 만들어줌
//		2. 일정 시간 이후 본래의 구역에 쌓여있는걸 부드럽게 집어넣고 부드럽게 제거해줌
//		3. 빠져나간 이후 임시공간 표기 해제
//		4. 빼주면서 페이드 아웃 및 위로 떠오르게 처리함
void UGameplayHUD::PlayNeutraAnimation(float InDeltaTime)
{
	// ==================================================
	// >>> 로직1 - 임시 공간으로 누적시킴
	//					(애니메이션 시간동안)
	// ==================================================
	if (bIsNeutraStacking)
	{
		mNeutraTempSlot->SetVisibility(ESlateVisibility::HitTestInvisible);
		mNeutraTempSlot->SetRenderOpacity(1.0f);
		mNeutraTempSlot->SetRenderTranslation(FVector2D(0.f, 0.f));

		float Progress;
		float AnimatedValue = GetAnimatedValueEaseOutExpo(
			Progress,
			mNeutraTempStartValue,
			mNeutraTempTargetValue,
			mNeutraTempAnimElapsed,
			mNeutraTempAnimDuration,
			InDeltaTime
		);

		// 실제 UI 에 업데이트
		UpdateNeutraTemp(AnimatedValue);
		
		// 애니메이션 중간에 새로 먹더라도 현재 위치를 시작점으로 하여 툭 튀지 않고 부드럽게 처리해줌
		mNeutraTempStartValue = AnimatedValue;

		// ==================================================
		// >>> 로직1b. 임시공간 누적시간 종료 처리
		// ==================================================
		if (Progress >= 1.0f)
		{
			bIsNeutraStacking = false;			// 밑에 쌓이는것은 중단하게끔 플래그 설정
			bIsNeutraTransfer = true;			// 이제 상단의 값으로 이관시키는 애니메이션을 켠다 
			
			//애니메이션을 시작을 위한 타이머 초기화 (보내는/받는 둘다 있음)
			mNeutraTransferToElapsed = 0.0f;
			mNeutraTransferFromElapsed = 0.0f;

			// 원본 값의 목표 애니메이션 값을 지금까지 누적된 값을 더한 값으로 설정
			mNeutraTargetValue += mNeutraTempStartValue;
			// 빠질 값의 시작점을 기억해둠
			mNeutraTransferStartValue = mNeutraTempStartValue;
		}
	}

	// ==================================================
	// >>> 로직2. 본 공간으로 받아오는 애님
	// ==================================================
	if (bIsNeutraTransfer)
	{
		float Progress;

		float AnimatedValue = GetAnimatedValueEaseOutExpo(
			Progress,
			mNeutraStartValue,						// 누적개념이므로 0 초기화 하면 안되는 공간
			mNeutraTargetValue,						// 누적개념이므로 0 초기화 하면 안되는 공간
			mNeutraTransferToElapsed,
			mNeutraAnimDuration,
			InDeltaTime
		);

		// 실제 UI 에 업데이트
		UpdateNeutraBase(AnimatedValue);
		// 마지막 업데이트 값 기억
		mNeutraStartValue = AnimatedValue;


	// ==================================================
	// >>> 로직2b. 쌓인 것을 비우는 애님
	// ==================================================
		AnimatedValue = GetAnimatedValueEaseOutExpo(
			Progress,
			mNeutraTransferStartValue,
			0.f,
			mNeutraTransferFromElapsed,
			mNeutraAnimDuration,
			InDeltaTime
		);

		// 실제 UI 에 업데이트
		UpdateNeutraTemp(AnimatedValue);
		// 마지막 업데이트 값 기억
		mNeutraTransferStartValue = AnimatedValue;

		// ==================================================
		// >>> 로직2c. 종료 전 페이드 아웃 및 살짝 떠오르게 처리
		// ==================================================
		
		// 페이드아웃 프로그레션
		mNeutraFadeOutElapsed += InDeltaTime;
		float FadeProgress = FMath::Clamp(mNeutraFadeOutElapsed / mNeutraFadeOutDuration, 0.f, 1.f);

		// 부드러운 알파 감소
		float Alpha = FAnimMathUtility::EaseOutExpo(1.f - FadeProgress); // 1 → 0

		// 부드러운 위치 상승 (예: Y축 기준 0 → -50)
		float OffsetY = FMath::Lerp(0.f, -20.f, FAnimMathUtility::EaseOutExpo(FadeProgress));

		// 적용
		mNeutraTempSlot->SetRenderOpacity(Alpha);
		mNeutraTempSlot->SetRenderTranslation(FVector2D(0.f, OffsetY));

		// ==================================================
		// >>> 로직2d. 상단 이관 애니메이션 종료 처리
		// ==================================================
		if (FadeProgress >= 1.0f)
		{
			mNeutraFadeOutElapsed = 0.0f;

			bIsNeutraTransfer = false;		// 상단 이관 애니메이션 종료

			if(!bIsNeutraStacking)
				mNeutraTempSlot->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

float UGameplayHUD::GetAnimatedValueEaseOutExpo(
	float& Progress,
	float StartValue,
	float TargetValue,
	float& ElapsedTime,
	float Duration,
	float InDeltaTime,
	bool bClampOutput)
{
	ElapsedTime += InDeltaTime;
	Progress = FMath::Clamp(ElapsedTime / Duration, 0.f, 1.f);
	float CurvedAlpha = FAnimMathUtility::EaseOutExpo(Progress);

	float AnimatedValue = FMath::Lerp(StartValue, TargetValue, CurvedAlpha);

	if (bClampOutput)
	{
		AnimatedValue = FMath::Clamp(AnimatedValue, FMath::Min(StartValue, TargetValue), FMath::Max(StartValue, TargetValue));
	}

	return AnimatedValue;
}

void UGameplayHUD::PlayWinAnimation()
{
	// 1. MainHUD 흩어지듯이 흔들리면서 페이드 아웃
	UE_LOG(LogTemp, Warning, TEXT("PlayWinAnimation!"));
	
	if (!bGameFinished)
	{
		bGameFinished = true;

		// 업그레이드 패널 열려있을 수 있으니 닫기
		mUpgradePanelArea->SetVisibility(ESlateVisibility::Collapsed);

		//  글리치 흔들기 (10초간)
		ApplyGlitchEffect();

		// 페이드 아웃 (5초후)
		FTimerHandle TempHandle;
		float DelayFadeOut = 5.0f;
		GetWorld()->GetTimerManager().SetTimer(TempHandle, this, &UGameplayHUD::StartFadeOut, DelayFadeOut, false);
			
		// 효과음 재생
		if(!mWinAnimationStartSFX.IsNull())
		{
			if (GetWorld())
			{
				UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
				if (!FXManager)
					return;

				// BGM 재생 중지 -> 2.0 페이드 아웃
				FXManager->StopBGMWithFade(2.0f);

				FXManager->Play2DSound(GetWorld(), mWinAnimationStartSFX);
			}
		}
	}
}

void UGameplayHUD::ApplyGlitchEffect()
{
	const float Duration = 10.0f;
	const int32 FrameCount = 200; // 20프레임 정도로 흔들기
	const float Interval = Duration / FrameCount;

	for (int32 i = 0; i < FrameCount; ++i)
	{
		FTimerHandle TempHandle;
		FWidgetTransform GlitchTransform;
		GlitchTransform.Translation = FVector2D(FMath::RandRange(-10, 10), FMath::RandRange(-10, 10));
		GlitchTransform.Scale = FVector2D(FMath::FRandRange(0.95f, 1.05f), FMath::FRandRange(0.95f, 1.05f));

		GetWorld()->GetTimerManager().SetTimer(TempHandle, [this, GlitchTransform]()
			{
				UE_LOG(LogTemp, Warning, TEXT("Glitch Frame"));
				SetRenderTransform(GlitchTransform);
			}, Interval* i, false);
	}

	// 셰이크 효과음 재생
	if (!mWinAnimationShakeSFX.IsNull())
	{
		if (GetWorld())
		{
			UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
			if (!FXManager)
				return;

			FXManager->Play2DSound(GetWorld(), mWinAnimationShakeSFX);
		}
	}

}

void UGameplayHUD::StartFadeOut()
{
	mFadeElapsed = 0.0f;
	GetWorld()->GetTimerManager().SetTimer(mFadeHandle, this, &UGameplayHUD::UpdateFadeOut, 0.05f, true);

	UE_LOG(LogTemp, Warning, TEXT("HUD :: Fading Out. . . "));

	// FadeOut 효과음 재생
	if (!mWinAnimationCloseUpSFX.IsNull())
	{
		if (GetWorld())
		{
			UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
			if (!FXManager)
				return;

			FXManager->Play2DSound(GetWorld(), mWinAnimationCloseUpSFX);
		}
	}
}

// 타이머 로 반복호출댐
void UGameplayHUD::UpdateFadeOut()
{
	mFadeElapsed += 0.05f;
	const float FadeDuration = 5.0f;
	float Alpha = FMath::Clamp(1.0f - mFadeElapsed / FadeDuration, 0.0f, 1.0f);

	SetRenderOpacity(Alpha);
	
	UE_LOG(LogTemp, Warning, TEXT("HUD :: Fading Out. . . "));

	// 플레이어 점점 빠르게 회전시키면서 클로즈업
	if (APlayerCharacter* CustomPlayer = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
	{
		USpringArmComponent* SpringArm = CustomPlayer->GetSpringArmComponent();
		if (SpringArm)
		{
			// 1. 타깃 암 렝스 점점 줄이기 (클로즈업) 
			// SpringArm -> 타깃 암 렝스  목적지   -84.35
			float StartLength = 1500.0f;
			float TargetLength = -84.35f;
			float CurrentLength = FMath::Lerp(StartLength, TargetLength, 1.0f - Alpha);
			SpringArm->TargetArmLength = CurrentLength;

			// 2. 점점 빠르게 Yaw 회전시키기
			FRotator CurrentRotation = SpringArm->GetRelativeRotation();
			float RotationSpeed = FMath::Lerp(30.0f, 300.0f, 1.0f - Alpha); // 점점 빨라짐
			CurrentRotation.Yaw -= RotationSpeed * 0.05f; // 타이머 Tick마다 증가
			SpringArm->SetRelativeRotation(CurrentRotation);
		}
	}
	
	// 1초 남았을때 리절트 판은 페이드 인으로 등장한다
	if (Alpha <= 0.2f && !bScoreBoardStart)
	{
		bScoreBoardStart = true;

		if (UGameResults* GameResultUI = CWidgetManager::GetInst()->FindWidget<UGameResults>(TEXT("GameResults")))
		{
			GameResultUI->StartGameResults();
		}
	}

	if (Alpha <= 0.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUD :: Faded out!"));
		GetWorld()->GetTimerManager().ClearTimer(mFadeHandle);
		//UGameplayStatics::SetGamePaused(GetWorld(), true);
	}
}


void UGameplayHUD::PlayFailAnimation()
{
}


// 개발용 업데이트 함수
void UGameplayHUD::UpdateDevProgressionInfo(int32 PhaseNum, const FString& PhaseElapsedInfo, float PhaseProgress, const FString& TotalElapsedInfo, float TotalProgress)
{

	FString OutString = FString::FromInt(PhaseNum);
	mDevPhase->SetText(FText::FromString(OutString));

	//OutString = FString::Printf(TEXT("%0.2f s"), PhaseElapsedTime);
	mDevPhaseElapsed->SetText(FText::FromString(PhaseElapsedInfo));

	OutString = FString::Printf(TEXT("%0.2f %%"), PhaseProgress * 100.0f );
	mDevPhaseProgress->SetText(FText::FromString(OutString));

	//OutString = FString::Printf(TEXT("%0.2f s"), TotalElapsedTime);
	mDevTotalElapsed->SetText(FText::FromString(TotalElapsedInfo));

	OutString = FString::Printf(TEXT("%0.2f %%"), TotalProgress * 100.0f );
	mDevTotalProgress->SetText(FText::FromString(OutString));
}

void UGameplayHUD::UpdateDevPoolingProjectile(const FString& PoolInfo)
{
	if(mDevPoolProjectile)
		mDevPoolProjectile->SetText(FText::FromString(PoolInfo));;

} 

void UGameplayHUD::UpdateDevPoolingHPBar(const FString& PoolInfo)
{
	if(mDevPoolHPBar)
		mDevPoolHPBar->SetText(FText::FromString(PoolInfo));;

}

void UGameplayHUD::UpdateDevPoolingFCT(const FString& PoolInfo)
{

	if(mDevPoolFCT)
		mDevPoolFCT->SetText(FText::FromString(PoolInfo));;

}

void UGameplayHUD::UpdateDevPoolingLootExp(const FString& PoolInfo)
{
	if(mDevPoolLootExp)
		mDevPoolLootExp->SetText(FText::FromString(PoolInfo));;
}

void UGameplayHUD::UpdateDevPoolingLootNeutra(const FString& PoolInfo)
{
	if (mDevPoolLootNeutra)
		mDevPoolLootNeutra->SetText(FText::FromString(PoolInfo));;
}

FReply UGameplayHUD::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("UGameplayHUD::NativeOnPreviewKeyDown Called"));

	if (InKeyEvent.GetKey() == mOptionKey)
	{
		ToggleOptionBox();
		return FReply::Handled();
	}

	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

void UGameplayHUD::ToggleOptionBox()
{
	ESlateVisibility OptionBoxVisibility = mOptionBox->GetVisibility();
	mOptionBox->SetVisibility((OptionBoxVisibility == ESlateVisibility::Collapsed) ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	if (mOptionBox->IsVisible())
	{
		if (mOption)
		{
			mOption->SetFocus();
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("UGameplayHUD::ToggleOptionBox() is Null"));
		}
		UGameplayStatics::SetGamePaused(GetWorld(), true);
	}
	else
	{
		GetGameInstance()->GetSubsystem<UFXManagerSubsystem>()->SaveOptionData();
		SetFocus();
		UGameplayStatics::SetGamePaused(GetWorld(), false);
	}
}

void UGameplayHUD::SetOptionKey(FKey OptionKey)
{
	mOptionKey = OptionKey;
}


void UGameplayHUD::ToggleDevPanel1()
{
#if WITH_EDITOR
	// SizeBoxDevPanel1
	if(mDevPanel)
	{
		UE_LOG(LogTemp, Warning, TEXT("ToggleDevPanel Entered"));
		if(mDevPanel->IsVisible())
			mDevPanel->SetVisibility(ESlateVisibility::Collapsed);
		else
			mDevPanel->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
#endif
}

void UGameplayHUD::UpdateDevEnemySpawnInfo(int32 CurrentPhaseIndex, const FString& SpawnPlan)
{
#if WITH_EDITOR
	mDevSpawnPhase->SetText(FText::FromString(FString::FromInt(CurrentPhaseIndex)));
	mDevSpawnPlans->SetText(FText::FromString(SpawnPlan));
#endif
}
