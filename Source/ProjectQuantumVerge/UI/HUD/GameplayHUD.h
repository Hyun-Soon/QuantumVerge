// Fill out your copyright notice in the Description page of Project Settings.
// Filename: UGameplayHUD.h
// Description: 전투 레벨 중 화면 전체에 그려지는 HUD 위젯 클래스
// Author: 현승학
// Date: 2025-07-10
// Related: UserWidgetBase.h  UIInfo.h, WidgetManager.h

#pragma once

#include "GameInfo.h"
#include "UI/UserWidgetBase.h"
#include "GameplayHUD.generated.h"

// [Class] UGameplayHUD
// Description: 전투 레벨 중 화면 전체에 뿌려주는 정보입니다.
// Usage: 레벨 시작 시 그려지며  플레이어 스킬, HP, 레벨 트랜지션 타이머, 보스 HP, 자원, 미니맵등이 포함됩니다

class UGameResults;
class UFloatingCombatText;
class UFLoatingHPBar;
class AEnemyBase;
class UUpgradeSkillSelectionPanel;


UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayHUD : public UUserWidgetBase
{
	GENERATED_BODY()
	
	
public:
	UGameplayHUD(const FObjectInitializer& ObjectInitializer);

private:
	/* ---------------------------------------------------------------------------------------------------
			▶ [UPGRADE PANELS] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
	TArray<UUpgradeSkillSelectionPanel*>		mUpgradePanels;
	TObjectPtr<UCanvasPanel>						mUpgradePanelArea;
	TObjectPtr<UCanvasPanel>						mRootCanvas;
	TObjectPtr<USoundBase>							mUpgradePanelOpenSFX;
	bool															bPlayUpgradePanelAnim = false;
	float															mUpgradePanelElapsedTime = 0.f;
	float															mUpgradePanelPlayTime = 0.5f;


	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | PLAYER | HP] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	TObjectPtr<UProgressBar>							mPrgPlayerHP;
	TObjectPtr<UTextBlock>							mTxtPlayerHP;
	TObjectPtr<UProgressBar>							mPrgPlayerXP;
	TObjectPtr<UTextBlock>							mTxtLevel;


	TObjectPtr<USizeBox>								mOptionBox;
	TObjectPtr<UUserWidget>							mOption;
	TObjectPtr<UImage>									mOptionBackground;
	FKey															mOptionKey;
	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | PLAYER | RESOURCES ] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	TObjectPtr<UHorizontalBox>						mNeutraTempSlot;
	TObjectPtr<UTextBlock>							mTxtTempNeutra;
	TObjectPtr<UTextBlock>							mTxtBaseNeutra;


	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | DYNAMIC UI PARENT SLOT] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	TObjectPtr<UCanvasPanel>						mDynamicWidgetContainer;

	
public:
	TObjectPtr<USizeBox>								mOptions;
	//TObjectPtr<UUserWidget>							mOptions;

	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | PROGRESSION BAR] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	TObjectPtr<UProgressBar>							mPrgTransitionTimer;
	TObjectPtr<UTextBlock>							mTxtTransitionTimerTitle;

	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | PROGRESSION BAR] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	TObjectPtr<UTextBlock>							mDevPhase;
	TObjectPtr<UTextBlock>							mDevPhaseElapsed;
	TObjectPtr<UTextBlock>							mDevPhaseProgress;
	TObjectPtr<UTextBlock>							mDevTotalElapsed;
	TObjectPtr<UTextBlock>							mDevTotalProgress;
	TObjectPtr<UTextBlock>							mDevPoolProjectile;
	TObjectPtr<UTextBlock>							mDevPoolHPBar;
	TObjectPtr<UTextBlock>							mDevPoolFCT;
	TObjectPtr<UTextBlock>							mDevPoolLootExp;
	TObjectPtr<UTextBlock>							mDevPoolLootNeutra;

	TObjectPtr<UTextBlock>							mDevSpawnPhase;
	TObjectPtr<UTextBlock>							mDevSpawnPlans;

//public:
//	void GetAttachTarget(UCanvasPanel* &OutSlot) const
//	{
//		if (!mDynamicWidgetContainer)
//			return;
//
//		OutSlot =  mDynamicWidgetContainer;
//	}
//
//	UCanvasPanel* GetAttachTarget() const
//	{
//		if(mDynamicWidgetContainer)
//			return Cast<UCanvasPanel>(mDynamicWidgetContainer);
//
//		return nullptr;
//	}

private:
	virtual void NativeOnInitialized();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);


	/* ---------------------------------------------------------------------------------------------------
			▶ [HUD | SKILL BAR] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	// 스킬바의 쿨다운 멤버
	TArray<TObjectPtr<UProgressBar>>		mPrgSkillCDs;
	// 스킬바의 각 스킬 아이콘
	TArray<TObjectPtr<UImage>>					mSkillIcons;
	// 각 스킬의 등급 구역(캔버스)
	TArray<TObjectPtr<UCanvasPanel>>		mUpgradeArea;
	// 각 스킬의 등급텍스트
	TArray<TObjectPtr<UTextBlock>	>			mTxtUpgrades;
		
	
	/* ---------------------------------------------------------------------------------------------------
			▶ [LEVEL UP ANIM MEMBER] Begin
					Author : 승학
		---------------------------------------------------------------------------------------------------*/
private:
	float														mLevelUpAnimElapsed = 0.0f;
	float														mLevelUpAnimDuration = 0.33f;

	bool														bIsLevelUpAnimating = false;
		   
	   
	/* ---------------------------------------------------------------------------------------------------
			▶ [XP ANIM MEMBER] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	float														mXPAnimElapsed = 0.0f;
	float														mXPAnimDuration = 1.33f;
	
	float														mXPStartValue = 0.f;
	float														mXPTargetValue = 0.f;

	float														mXPCurrentAnimatingValue = 0.f;

	bool														bIsXPAnimating = false;


	/* ---------------------------------------------------------------------------------------------------
			▶ [Neutra] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
private:
	float														mNeutraTransitionElapsed = 0.f;
	float														mNeutraTransitionThresold = 2.00f;

	float														mNeutraAnimDuration = 1.50f;
	float														mNeutraStartValue = 0.f;
	float														mNeutraTargetValue = 0.f;
	float														mNeutraLastUIUpdateValue = 0.f;

	float														mNeutraTransferToElapsed = 0.0f;
	float														mNeutraTransferFromElapsed = 0.0f;
	float														mNeutraTransferStartValue = 0.0f;

	float														mNeutraTempAnimElapsed = 0.0f;
	float														mNeutraTempAnimDuration = 2.0f;
	float														mNeutraTempStartValue = 0.f;
	float														mNeutraTempTargetValue = 0.f;
	
	float														mNeutraFadeOutElapsed = 0.f;
	float														mNeutraFadeOutDuration = 1.50f;

	bool														bIsNeutraStacking = false;
	bool														bIsNeutraTransfer = false;
	
	
	/* ---------------------------------------------------------------------------------------------------
		▶ [TRANSITION SFX] Begin
				Author : 승학
	--------------------------------------------------------------------------------------------------- */
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mWinAnimationStartSFX;
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mWinAnimationShakeSFX;
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mWinAnimationCloseUpSFX;


	/* ---------------------------------------------------------------------------------------------------
			▶ [SKILL UPGRADE FUNCTIONS] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
public:
	// 생성된 업그레이드 선택지를 받아 UI 를 띄우고 내용을 구성함
	void LaunchSkillUpgradePanel(TArray<FSkillUpgradeOption> InOptions);
	// 스킬 업그레이드를 선택 완료 후 실행 
	// 주로 숨김처리,  게임 재개, 애니메이션 있다면 수행  등
	void PostSkillUpgrade(ERewardType Result);
	// 레벨업 선택지 나올 때 재생되는 UI 애니메이션
	void PlayAnimationOnOpenUpgradePanel(float DeltaTime);
	// 업그레이드 스킬바 UI 에 반영
	void OnSkillUpgraded(int32 SlotIndex, int32 TotalUpgradeCount);

	/* ---------------------------------------------------------------------------------------------------
			▶ [SKILL SLOT UPDATE FUNCTIONS] Begin
					Author : 승학
		--------------------------------------------------------------------------------------------------- */
public:
	//스킬 인덱스에 일치하는 슬롯 UI 정보 초기화
	bool SetSkillSlotUI(UPlayerSkillData* SkillData, int32 Index);
	//스킬 인덱스에 일치하는 UI 슬롯 감추기 -> 일반적으로 RemoveSkill 했을 때
	bool HideSkillSlotUI(int32 Index);


	/* ---------------------------------------------------------------------------------------------------
			▶ [INITIALIZE DELEGATE] Begin
					Author : 승학
	--------------------------------------------------------------------------------------------------- */
public:
	// [Function] BindToAttribute
	// Description: 
	//		수동으로 호출하여 이 UI 와 GAS 가 상호작용할 델리게이트 바인딩을 실행합니다. 
	//		호출 시점은 플레이어가 빙의된 이후 (플레이어의 BeginPlay() )로 설계합니다 
	// Parameters:
	//     - UAbilitySystemComponent* ASC: 플레이어의 GAS 컴포넌트 주소
	void BindToAttribute(UAbilitySystemComponent* ASC);


	/* ---------------------------------------------------------------------------------------------------
			▶ [UI UPDATE FUNCTIONS] Begin
					Author : 승학
	--------------------------------------------------------------------------------------------------- */
private:
	// [Function] UpdatePlayerHP
	// Description: 
	//		플레이어HP 변동을 UI 에 반영합니다. GAS 델리게이트로부터 얻은 정보를 넘겨받아서 적용합니다
	//		GAS 에서는 한 요소만 건네주므로 Max HP 반영을 위해 플레이어의 ASC 접근을 추가 수행합니다
	// Parameters:
	//		- float NewValue: 새로운 HP 값
	void UpdatePlayerHP(float NewValue);

	// [Function] UpdatePlayerLevel
	// Description: 
	//		플레이어 Level Attribute 변동을 UI 에 반영합니다. 
	// Parameters:
	//		- float NewLevel: 새로운 Level 값
	void UpdatePlayerLevel(float NewLevel);

	// [Function] UpdatePlayerExpCurrent
	// Description: 
	//		플레이어 Exp Attribute 변동을 UI 에 반영합니다. 
	// Parameters:
	//		- float NewExp: 새로운 Exp 값
	void UpdatePlayerExpCurrent(float NewExp);

public:
	// [Function] UpdateTransitionTimer
	// Description: 
	//		진행률 타이머바를 갱신합니다 
	// Parameters:
	//		- bool IsShow : UI 가 보일지 아닐지 결정
	//		- float Percent : 프로그레션 정도, 기본 0%
	//		- FLinearColor TimerColor : 프로그레션 바의 색상, 기본 화이트
	//		- const FString& Title : 밑에 표기되는 타이틀 텍스트, 기본 값 빈 문자
	void UpdateTransitionTimer(bool IsShow, float Percent =0.0f, FLinearColor TimerColor = FLinearColor(1,1,1,1), const FString& Title = FString(TEXT("")));

private:
	// [Function] UpdateNeutraTemp
	// Description: 
	//		플레이어 뉴트라가 임시로 스택되는 공간을 업데이트 합니다
	// Parameters:
	//		- float NewNeutra: 전달받는 증가된 뉴트라 값
	void UpdateNeutraTemp(float NewNeutra);

	// [Function] UpdateNeutraBase
	// Description: 
	//		플레이어의 전체 뉴트라 량을 보여주는 공간을 업데이트 합니다
	// Parameters:
	//		- float NewNeutra: 전달받는 증가된 뉴트라 값
	void UpdateNeutraBase(float NewNeutra);

public:
	// [Function] UpdateSkillProgress
	// Description: 
	//		해당 인덱스 스킬 슬롯을 업데이트 합니다
	// Parameters:
	//		- float NewPercent : 쿨다운 경과율
	//     - int32 SkillIndex : 업데이트를 반영 할 스킬 슬롯 인덱스
	void UpdateSkillProgress(float NewPercent, int32 SkillIndex);


	/* ---------------------------------------------------------------------------------------------------
			▶ [ATTRIBUTESET CHANGE DELEGATES] Begin
					Author : 승학
	--------------------------------------------------------------------------------------------------- */
public:
	// [Function] OnHealthChanged
	// Description: 
	//		GAS 어트리뷰트 값 변동에 호출되는 델리게이트 함수. HP 값이 바뀔 때 호출합니다
	// Parameters:
	//		- const FOnAttributeChangeData& Data: 해당 이벤트를 발동시킨 특정 어트리뷰트의 상세 데이터 
	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnLevelChanged(const FOnAttributeChangeData& Data);
	void OnExpCurrentChanged(const FOnAttributeChangeData& Data);
	void OnNeutraChanged(const FOnAttributeChangeData& Data);


	/* ---------------------------------------------------------------------------------------------------
			▶ [INITIALIZE PANELS] Begin
					Author : 승학
	--------------------------------------------------------------------------------------------------- */
	// 1. 애니메이션 준비값 설정 함수 (여기서는 애니메이션 출발점의 기본 세팅을 하고 Tick 에서 실시간으로 리턴값을 받도록 처리함)
private:
	void InitAnimateLevel(float OldValue, float NewValue);
	void InitAnimateXPProgress(float OldValue, float NewValue);
	void InitAnimateNeutraProgress(float OldValue, float NewValue);


	/* ---------------------------------------------------------------------------------------------------
			▶ [PLAY SEPARATE ANIMATION] Begin
					Author : 승학
	--------------------------------------------------------------------------------------------------- */
private:
	// 틱마다 재생할 애니메이션
	void PlayLevelUpAnimation(float InDeltaTime);
	void PlayXPBarAnimation(float InDeltaTime);
	void PlayNeutraAnimation(float InDeltaTime);
	
	// 현재 값을 애니메이션 값으로 반환해주는 공통 함수 
	float GetAnimatedValueEaseOutExpo(float& Progress, float StartValue, float TargetValue, float& ElapsedTime, float Duration, float InDeltaTime, bool bClampOutput = true);


public:
	// 게임 승리 시 애니메이션
	void PlayWinAnimation();
	void ApplyGlitchEffect();
	void StartFadeOut();
	void UpdateFadeOut();
private:
	bool							bGameFinished = false;
	float							mFadeElapsed = 0.0f;
	FTimerHandle			mFadeHandle;

	bool							bScoreBoardStart = false;


public:
	// 게임 실패 시 애니메이션
	void PlayFailAnimation();


public:
	void UpdateDevProgressionInfo(int32 PhaseNum, const FString& PhaseElapsedInfo, float PhaseProgress, const FString& TotalElapsedInfo, float TotalProgress);
	void UpdateDevPollingInfo(const FString& PoolProjectile, const FString& PoolHPBar, const FString& PoolFCT);

	void UpdateDevPoolingProjectile(const FString& PoolInfo);
	void UpdateDevPoolingHPBar(const FString& PoolInfo);
	void UpdateDevPoolingFCT(const FString& PoolInfo);
	void UpdateDevPoolingLootExp(const FString& PoolInfo);
	void UpdateDevPoolingLootNeutra(const FString& PoolInfo);

protected:
	//Game Paused 상태에서도 키 입력 감지하기 위해 NativeOnPreviewKeyDown 사용
	FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent);

public:
	void ToggleOptionBox();
	void SetOptionKey(FKey OptionKey);


	// =========================
	// >>> Development Handler : Toggle Dev Panel #1
	// =========================
	private:
		TObjectPtr<UCanvasPanel>			mDevPanel;

	public:
		void ToggleDevPanel1();
		void UpdateDevEnemySpawnInfo(int32 CurrentPhaseIndex, const FString& SpawnPlan);


};
