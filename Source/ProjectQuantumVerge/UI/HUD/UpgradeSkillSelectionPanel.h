// Fill out your copyright notice in the Description page of Project Settings.
// Filename: UpgradeSkillSelectionPanel.h
// Description: 퀘스트의 수락, 진행, 완료를 제어하는 클래스
// Author: 현승학
// Date: 2025-07-29
// Related: SkillManagerComponent.h

#pragma once

#include "GameInfo.h"
#include "SkillManagerComponent.h"
#include "UI/UserWidgetBase.h"
#include "UpgradeSkillSelectionPanel.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UUpgradeSkillSelectionPanel : public UUserWidgetBase
{
	GENERATED_BODY()
	
public:
	UUpgradeSkillSelectionPanel(const FObjectInitializer& ObjectInitializer);
	
protected:
	// 이 위젯이 들어있는 상위 스케일박스 이걸 조절해서 버튼 클릭시 작아지게 만들고 있다
	TObjectPtr<UScaleBox>			mScaleBox;

	// 기타 위젯내 비주얼 요소들
	TObjectPtr<UTextBlock>		mTxtHeader;
	
	TObjectPtr<UTextBlock>		mDisplayName;
	TObjectPtr<UTextBlock>		mDescription;
	TObjectPtr<UImage>				mSkillIcon;

	TObjectPtr<UImage>				mImgBG;

	// *중요 업그레이드 또는 스킬 생성 함수로 연결하는 버튼
	TObjectPtr<UButton>				mBtnSelection;

	// **가장 중요함
	//  이 패널에 할당된 스킬업그레이드옵션 정보
 	FSkillUpgradeOption				mSkillUpgradeOption;

protected:
	virtual void NativeOnInitialized() override;

public:
	void SetSelectionInfo(FSkillUpgradeOption InOption);

protected:
	// 클릭을 마무리하면 스킬 또는 업그레이드를 데이터에 기반하여 수행한다
	UFUNCTION()
	void BtnSelectionOnClicked();

	UFUNCTION()
	void BtnSelectionOnHovered();

	UFUNCTION()
	void BtnSelectionOnUnhovered();

	UFUNCTION()
	void BtnSelectionOnPressed();

	UFUNCTION()
	void BtnSelectionOnReleased();
};
