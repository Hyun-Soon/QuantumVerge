#pragma once

#include "UIInfo.h"
#include "UI/UserWidgetBase.h"
#include "UILevelDescription.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UUILevelDescription : public UUserWidgetBase
{
	GENERATED_BODY()
	
public:
	UUILevelDescription(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized();

public:
	void SetInformation(FLevelInfo** LevelInfo);
	
protected:
	TObjectPtr<UImage> mLevelImage;
	TObjectPtr<UTextBlock> mLevelName;
	TObjectPtr<UTextBlock> mLevelDifficulty;
	TObjectPtr<UMultiLineEditableTextBox> mLevelDescription;
	TObjectPtr<UButton>	mPlayButton;
	TObjectPtr<UButton>	mBackButton;

protected:
	UFUNCTION()
	void PlayTestLevel();

	UFUNCTION()
	void BackButtonClicked();
};
