// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameResults.h
// Description: 게임 종료 : HUD 제거 이후 등장하는 UI, 스코어보드가 포함되며 리스트뷰를 연결한다
// Author: 현승학
// Date: 2025-08-02
// Related: ListViewSkillStats.h

#pragma once

#include "UI/UserWidgetBase.h"
#include "GameResults.generated.h"

class UListViewSkillStats;

// [Class] UGameResults
// Description: 게임 성공 및 실패 시 UI ,트랜지션과 통계표를 포함한다
// Usage: 게임 성공 및 실패 분기에서 애니메이션과 함께 처리된다.
UCLASS()
class PROJECTQUANTUMVERGE_API UGameResults : public UUserWidgetBase
{
	GENERATED_BODY()
	
public:
	UGameResults(const FObjectInitializer& ObjectInitializer);
	
private:
	// 애니메이션 이름들
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FadeIn;


	// 애니메이션 요소들
	FTimerHandle ImpactStepTimer;
	float FadeTickRate = 0.05f;

	UPROPERTY()
	bool bStep2Complete = false;

	// 위젯 항목들
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel>		mCenterTextArea;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel>		mDescriptionArea;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock>			mTxtCompletion;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock>			mTxtDescription;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox>				mResultBoard;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton>					mBtnMain;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UListView>				mListViewCombatStat;

private:
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mEndMessagePopSFX;
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mEndMessageSubPopSFX;
	UPROPERTY(EditAnywhere, Category = "GameCompletion Audio Effects")
	TSoftObjectPtr<USoundBase>						mScoreBoardFadeInSFX;

private:
	virtual void NativeOnInitialized();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

private:
	UFUNCTION(BlueprintCallable)
	void BtnMainOnClicked();

public:
	UFUNCTION(BlueprintCallable)
	void StartGameResults();


	// 등장 애니메이션 들
private:
	UFUNCTION()
	void OnFadeInFinished();

	// 아래 애니메이션은 순서대로 진행함 
	void PlayCenterTextImpact();
	void PlayDescriptionImpact();
	void PlayFinalTransition();

/* ---------------------------------
   ▶ [통계 리스트 뷰 함수] Begin
				Author : 승학
   --------------------------------- */
public:
	void RefreshSkillStatsList();

};
