// Filename: UIMainMenu.h
// Description: 메인메뉴 위젯
// Author: 임현순
// Date: 2025-07-18
// Related: UserWidgetBase.h  UIInfo.h, WidgetManager.h

#pragma once

#include "UIInfo.h"
#include "UI/UserWidgetBase.h"
#include "UI/MainMenu/UILevelDescription.h"
#include "UI/MainMenu/UIOptions.h"
#include "UIMainMenu.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UUIMainMenu : public UUserWidgetBase
{
	GENERATED_BODY()

public:
	enum class EWindowType : uint8
	{
		Options,
		LevelList,
		LevelDescription,
	};

	UUIMainMenu(const FObjectInitializer& ObjectInitializer);

protected:
	TObjectPtr<UDataTable> mLevelDataTable;
	TMap<FName, FLevelInfo*> mLevelInfoMap;
	TMap<EWindowType, UWidget*> mWindowMap;

	TObjectPtr<UButton>	mLevelSelectionButton;
	TObjectPtr<UButton>	mOptionsButton;
	TObjectPtr<UButton>	mQuitButton;

	TObjectPtr<UUILevelDescription> mLevelDescriptionWindow;
	TObjectPtr<UUIOptions> mOptionsWindow;

	TObjectPtr<UListView> mLevelListWindow;

	TSoftObjectPtr<USoundBase> mMainMenuBGM;
	TObjectPtr<UAudioComponent> mBGMComponent;

	TSoftObjectPtr<USoundBase> mButtonHoveredSound;
	TSoftObjectPtr<USoundBase> mButtonClickedSound;


protected:
	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;

protected:
	void InitLevelInfoMap();

	//반드시 GetWidgetFromName 호출 후, 실행
	void PopulateLevelList();

public:
	void ShowOnlyWindow(EWindowType WindowType);

protected:
	void UpdateLevelDescription(FName LevelName);

protected:
	//Delegate 함수들
	UFUNCTION()
	void LevelSelectionClicked();

	UFUNCTION()
	void LevelSelectionHovered();

	UFUNCTION()
	void LevelSelectionUnHovered();

	UFUNCTION()
	void LevelListEntryClicked(UObject* Item);

	UFUNCTION()
	void LevelListEntryHoverChanged(UObject* Item, bool bIsHovered);

	UFUNCTION()
	void OptionsClicked();

	UFUNCTION()
	void OptionsHovered();

	UFUNCTION()
	void OptionsUnHovered();

	UFUNCTION()
	void QuitClicked();

	UFUNCTION()
	void QuitHovered();

	UFUNCTION()
	void QuitUnHovered();
};
