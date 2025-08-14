// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HUD/UpgradeSkillSelectionPanel.h"
#include "PlayerCharacter.h"
#include "Components/SkillManagerComponent.h"
#include "WidgetManager.h"
#include "GameplayHUD.h"

UUpgradeSkillSelectionPanel::UUpgradeSkillSelectionPanel(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UUpgradeSkillSelectionPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	mScaleBox = Cast<UScaleBox>(GetWidgetFromName(TEXT("ScaleBox")));

	mTxtHeader = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtHeader")));
	mDisplayName = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtDisplayName")));
	mDescription = Cast<UTextBlock>(GetWidgetFromName(TEXT("TxtDescription")));
	
	
	mImgBG = Cast<UImage>(GetWidgetFromName(TEXT("ImgBG")));
	mSkillIcon = Cast<UImage>(GetWidgetFromName(TEXT("ImgSkillIcon")));

	mBtnSelection = Cast<UButton>(GetWidgetFromName(TEXT("BtnSelect")));


	mBtnSelection->OnClicked.AddDynamic(this, &UUpgradeSkillSelectionPanel::BtnSelectionOnClicked);
	mBtnSelection->OnHovered.AddDynamic(this, &UUpgradeSkillSelectionPanel::BtnSelectionOnHovered);
	mBtnSelection->OnUnhovered.AddDynamic(this, &UUpgradeSkillSelectionPanel::BtnSelectionOnUnhovered);
	mBtnSelection->OnPressed.AddDynamic(this, &UUpgradeSkillSelectionPanel::BtnSelectionOnPressed);
	mBtnSelection->OnReleased.AddDynamic(this, &UUpgradeSkillSelectionPanel::BtnSelectionOnReleased);
	
}

void UUpgradeSkillSelectionPanel::SetSelectionInfo(FSkillUpgradeOption InOption)
{
	// 전달 받은 옵션 기억
	mSkillUpgradeOption = InOption;
	
	SetVisibility(ESlateVisibility::Visible);

	// UI 표기 정보 업데이트

	// 1. 헤더 (업그레이드 or 새 스킬)
	FString OutString;
	switch (mSkillUpgradeOption.RewardType)
	{
	case ERewardType::Upgrade:
		OutString = FString::Printf(TEXT("UPGRADE !"));
		mTxtHeader->SetText(FText::FromString(OutString));
		break;
	case ERewardType::NewSkill:
		OutString = FString::Printf(TEXT("NEW SKILL !"));
		mTxtHeader->SetText(FText::FromString(OutString));
		break;
	}
	
	// 2. 스킬 이름 및 업그레이드 표기
	mDisplayName->SetText(mSkillUpgradeOption.DisplayName);

	// 3. 누적 업그레이드 표기 또는 스킬 데이터의 디스크립션
	mDescription->SetText(mSkillUpgradeOption.Description);

	// 4. 아이콘 설정
	mSkillIcon->SetBrushFromTexture(mSkillUpgradeOption.RowSkillData->SkillIcon);

}


void UUpgradeSkillSelectionPanel::BtnSelectionOnClicked()
{
	// 옵션이 들어있는지 체크
	if (mSkillUpgradeOption.RowSkillData)
	{
		if(APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			if (APlayerCharacter* CustomPlayer = Cast<APlayerCharacter>(PC->GetPawn()))
			{
				if (USkillManagerComponent* SkillManager = CustomPlayer->GetSkillManagerComponent())
				{
					switch (mSkillUpgradeOption.RewardType)
					{
						// 업그레이드인경우  스킬매니저의 ApplyUpgrade 에 옵션 전달하여 호출
					case ERewardType::Upgrade:
						SkillManager->ApplyUpgrade(mSkillUpgradeOption);
						break;
						// 새 스킬인경우  스킬매니저의 AddSkill 에 옵션의 로우스킬데이터 전달하여 호출
					case ERewardType::NewSkill:
						SkillManager->AddSkill(mSkillUpgradeOption.RowSkillData);
						break;
					}
										

					if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
					{
						HUD->PostSkillUpgrade(mSkillUpgradeOption.RewardType);
					}
				}
			}
		}
	}
}

void UUpgradeSkillSelectionPanel::BtnSelectionOnHovered()
{
}

void UUpgradeSkillSelectionPanel::BtnSelectionOnUnhovered()
{
}

void UUpgradeSkillSelectionPanel::BtnSelectionOnPressed()
{

	if (mScaleBox)
	{
		FWidgetTransform Tform;
		Tform.Scale = FVector2D(0.93f);
		mScaleBox->SetRenderTransform(Tform);  //  (0.85f);  // 150% 스케일로 확대
	}
}

void UUpgradeSkillSelectionPanel::BtnSelectionOnReleased()
{
	if (mScaleBox)
	{
		FWidgetTransform Tform;
		Tform.Scale = FVector2D(1.0f);
		mScaleBox->SetRenderTransform(Tform);;  // 150% 스케일로 확대
	}
}