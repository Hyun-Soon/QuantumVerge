// Filename: UIOptions.h
// Description: 메인 메뉴의 옵션창
// Author: 임현순
// Date: 2025-07-18
// Related: UUSerWidgetBase.h, UUIMainMenu.h

#pragma once

#include "UIInfo.h"
#include "UI/UserWidgetBase.h"
#include "Sound/SoundClass.h"
#include "UIOptions.generated.h"

class UFXManagerSubsystem;

UCLASS()
class PROJECTQUANTUMVERGE_API UUIOptions : public UUserWidgetBase
{
	GENERATED_BODY()
	
public:
	UUIOptions(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

public:
	void ToggleOptions();
	void SaveAndCloseOptionUI();

//protected:
//	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	UFUNCTION()
	void OnBGMSliderChanged(float Value);

	UFUNCTION()
	void OnSFXSliderChanged(float Value);

	UFUNCTION()
	void OnVFXCheckBoxChanged(bool bIsChecked);

	UFUNCTION()
	void OnDamageDisplayCheckBoxChanged(bool bIsChecked);

	//UFUNCTION()
	//void OnBtnCloseClicked();
	//
	//UFUNCTION()
	//void OnBtnCloseHovered();
	//
	//UFUNCTION()
	//void OnBtnCloseUnHovered();

protected:
	TObjectPtr<USlider> mBGMSlider;
	TObjectPtr<USlider> mSFXSlider;
	TObjectPtr<UCheckBox> mVFXCheckBox;
	TObjectPtr<UCheckBox> mDamageDisplayCheckBox;

	//TObjectPtr<UButton>			mBtnClose;

	USoundClass* mBGMClass = nullptr;
	USoundClass* mSFXClass = nullptr;
	UFXManagerSubsystem* mFXManager = nullptr;
};
