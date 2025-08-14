// Fill out your copyright notice in the Description page of Project Settings.


#include "UIOptions.h"
#include "FXManagerSubsystem.h"
#include "CustomGameInstance.h"
#include "WidgetManager.h"
#include "Styling/SlateBrush.h"
#include "GameplayHUD.h"

UUIOptions::UUIOptions(const FObjectInitializer& ObjectInitializer)
	: UUserWidgetBase(ObjectInitializer)
{
	
}

void UUIOptions::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UE_LOG(LogTemp, Warning, TEXT("[0731] UUIOptions::NativeOnInitialized Called. Address : %p"), this);

	mBGMSlider = Cast<USlider>(GetWidgetFromName(TEXT("BGMSlider")));
	mSFXSlider = Cast<USlider>(GetWidgetFromName(TEXT("SFXSlider")));
	mVFXCheckBox = Cast<UCheckBox>(GetWidgetFromName(TEXT("VFXCheckBox"))); 
	mDamageDisplayCheckBox = Cast<UCheckBox>(GetWidgetFromName(TEXT("DamageDisplayCheckBox")));;


	FSliderStyle SliderStyle;
	//핸들 이미지 설정
	FSlateBrush HandleBrush;
	HandleBrush.TintColor = FSlateColor(FLinearColor::White);
	HandleBrush.ImageSize = FVector2D(32.0f, 32.0f);

	// 슬라이더 핸들 이미지 직접 지정
	SliderStyle.SetNormalThumbImage(HandleBrush);

	mBGMSlider->WidgetStyle = SliderStyle;
	mSFXSlider->WidgetStyle = SliderStyle;

	//mBtnClose = Cast<UButton>(GetWidgetFromName(TEXT("BtnClose")));

	mBGMSlider->OnValueChanged.AddDynamic(this, &UUIOptions::OnBGMSliderChanged);
	mSFXSlider->OnValueChanged.AddDynamic(this, &UUIOptions::OnSFXSliderChanged);
	mVFXCheckBox->OnCheckStateChanged.AddDynamic(this, &UUIOptions::OnVFXCheckBoxChanged);
	mDamageDisplayCheckBox->OnCheckStateChanged.AddDynamic(this, &UUIOptions::OnDamageDisplayCheckBoxChanged);
	
	//mBtnClose->OnClicked.AddDynamic(this, &UUIOptions::OnBtnCloseClicked);
	//mBtnClose->OnHovered.AddDynamic(this, &UUIOptions::OnBtnCloseHovered);
	//mBtnClose->OnUnhovered.AddDynamic(this, &UUIOptions::OnBtnCloseUnHovered);
}

void UUIOptions::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogTemp, Warning, TEXT("[0731] UUIOptions::NativeConstruct Called. Address : %p"), this);
	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (!FXManager)
		return;
	mFXManager = FXManager;

	UFXOptionSaveGame* OptionSetting = mFXManager->LoadOptionData();
	if (OptionSetting)
	{
		mFXManager->SetVFXEnabled(OptionSetting->bIsEnabledVFX);
		mFXManager->SetDamageDisplayEnabled(OptionSetting->bIsEnabledDamageDisplay);

		mBGMSlider->SetValue(OptionSetting->mBGMMultiplier);
		mSFXSlider->SetValue(OptionSetting->mSFXMultiplier);
		mVFXCheckBox->SetCheckedState(OptionSetting->bIsEnabledVFX ? ECheckBoxState::Checked : ECheckBoxState::Unchecked);
		mDamageDisplayCheckBox->SetCheckedState(OptionSetting->bIsEnabledDamageDisplay ? ECheckBoxState::Checked : ECheckBoxState::Unchecked);
	}


	//SetIsFocusable(true);
	//SetKeyboardFocus();
}

void UUIOptions::ToggleOptions()
{
	ESlateVisibility OptionVisibility = GetVisibility();
	SetVisibility((OptionVisibility == ESlateVisibility::Collapsed) ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (IsVisible())
	{
		SetFocus();

		UGameplayStatics::SetGamePaused(GetWorld(), true);

		if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
		{
			HUD->ToggleOptionBox();
		}
	}
	else
		UGameplayStatics::SetGamePaused(GetWorld(), false);
}

void UUIOptions::SaveAndCloseOptionUI()
{
	mFXManager->SaveOptionData();
	SetVisibility(ESlateVisibility::Collapsed);
}

//FReply UUIOptions::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
//{
//	UE_LOG(LogTemp, Warning, TEXT("UUIOptions::NativeOnPreviewKeyDown Called"));
//	if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
//	{
//		if (InKeyEvent.GetKey() == EKeys::E)
//		{
//			HUD->ToggleOptionBox();
//			return FReply::Handled();
//		}
//	}
//
//	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
//}

void UUIOptions::OnBGMSliderChanged(float Value)
{
	if (!mFXManager)
		return;
	mFXManager->SetBGMVolume(Value);
}

void UUIOptions::OnSFXSliderChanged(float Value)
{
	if (!mFXManager)
		return;
	mFXManager->SetSFXVolume(Value);
}

void UUIOptions::OnVFXCheckBoxChanged(bool bIsChecked)
{
	if (!mFXManager)
		return;
	mFXManager->SetVFXEnabled(bIsChecked);
}

void UUIOptions::OnDamageDisplayCheckBoxChanged(bool bIsChecked)
{
	if (!mFXManager)
		return;
	mFXManager->SetDamageDisplayEnabled(bIsChecked);
}


//void UUIOptions::OnBtnCloseClicked()
//{
//	//InGame
//	if(UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
//	{
//		HUD->ToggleOptionBox();
//		UGameplayStatics::SetGamePaused(GetWorld(), false);
//	}
//
//	SaveAndCloseOptionUI();
//}

//void UUIOptions::OnBtnCloseHovered()
//{
//	PlayWidgetAnimation(TEXT("CloseButtonScale"));
//}
//
//void UUIOptions::OnBtnCloseUnHovered()
//{
//	PlayWidgetAnimation(TEXT("CloseButtonScale"), 0.0f, 1.0f, false);
//}

