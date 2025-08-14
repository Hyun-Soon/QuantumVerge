// Fill out your copyrght notice in the Description page of Project Settings.


#include "UILevelDescription.h"
#include "UIMainMenu.h"

UUILevelDescription::UUILevelDescription(const FObjectInitializer& ObjectInitializer)
	: UUserWidgetBase(ObjectInitializer)
{
	mWidgetName = TEXT("LevelDescription");
}

void UUILevelDescription::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	mLevelImage = Cast<UImage>(GetWidgetFromName(TEXT("LevelImage")));
	mLevelName = Cast<UTextBlock>(GetWidgetFromName(TEXT("LevelName")));
	mLevelDifficulty = Cast<UTextBlock>(GetWidgetFromName(TEXT("LevelDifficulty")));
	mLevelDescription = Cast<UMultiLineEditableTextBox>(GetWidgetFromName(TEXT("LevelDescription")));
	mPlayButton = Cast<UButton>(GetWidgetFromName(TEXT("ButtonPlay")));
	mBackButton = Cast<UButton>(GetWidgetFromName(TEXT("ButtonBack")));

	mPlayButton->OnClicked.AddDynamic(this, &UUILevelDescription::PlayTestLevel);
	mBackButton->OnClicked.AddDynamic(this, &UUILevelDescription::BackButtonClicked);
}

void UUILevelDescription::SetInformation(FLevelInfo** LevelInfo)
{
	if (!LevelInfo)
		return;

	FLevelInfo* Info = *LevelInfo;
	if (Info->Level.IsNull() || !Info->Thumbnail || Info->Description.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("[UUILevelDescription] Level Information is Empty"));
		return;
	}

	mLevelName->SetText(FText::FromString(Info->Level.GetAssetName()));
	FSlateBrush Brush;
	Brush.SetResourceObject(Info->Thumbnail);
	mLevelImage->SetBrush(Brush);
	mLevelDifficulty->SetText(FText::FromString(FString::ChrN(Info->Difficulty, '*')));

	FString Description = Info->Description;
	FString DescriptionWithNewLine = Description.Replace(TEXT("  "), TEXT("\n"));
	mLevelDescription->SetText(FText::FromString(DescriptionWithNewLine));
}

void UUILevelDescription::PlayTestLevel()
{
	UGameplayStatics::OpenLevel(GetWorld(), FName(mLevelName->GetText().ToString()));
}

void UUILevelDescription::BackButtonClicked()
{
	UUIMainMenu* MainMenu = Cast<UUIMainMenu>(mParentWidget);
	if (MainMenu)
		MainMenu->ShowOnlyWindow(UUIMainMenu::EWindowType::LevelList);
}
