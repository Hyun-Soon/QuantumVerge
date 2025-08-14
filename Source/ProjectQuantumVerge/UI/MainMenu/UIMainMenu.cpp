#include "UIMainMenu.h"
#include "CustomGameInstance.h"
#include "GameInfo.h"
#include "LevelItemData.h"
#include "LevelListItemWidget.h"
#include "FXManagerSubsystem.h"


UUIMainMenu::UUIMainMenu(const FObjectInitializer& ObjectInitializer)
	: UUserWidgetBase(ObjectInitializer)
{
	mWidgetName = TEXT("MainMenu");

	mMainMenuBGM = TSoftObjectPtr<USoundBase>(FSoftObjectPath(TEXT("/Script/Engine.SoundWave'/Game/Sounds/bgm/space_line-27593.space_line-27593'")));


	static ConstructorHelpers::FObjectFinder<UDataTable> LevelDT(TEXT("/Script/Engine.DataTable'/Game/Blueprint/LevelList/LevelList.LevelList'"));
	if (LevelDT.Succeeded())
	{
		mLevelDataTable = LevelDT.Object;
	}

	mButtonHoveredSound = TSoftObjectPtr<USoundBase>(FSoftObjectPath(TEXT("/Script/Engine.SoundWave'/Game/Free_UI/WAV/Abstract1.Abstract1'")));
	mButtonClickedSound = TSoftObjectPtr<USoundBase>(FSoftObjectPath(TEXT("/Script/Engine.SoundWave'/Game/Free_UI/WAV/Minimalist10.Minimalist10'")));
}	


void UUIMainMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UE_LOG(LogTemp, Warning, TEXT("[0731] UUIMainMenu::NativeOnInitialized() Called"));

	mLevelSelectionButton = Cast<UButton>(GetWidgetFromName(TEXT("ButtonLevelSelection")));
	mOptionsButton = Cast<UButton>(GetWidgetFromName(TEXT("ButtonOptions")));
	mQuitButton = Cast<UButton>(GetWidgetFromName(TEXT("ButtonQuit")));

	mLevelDescriptionWindow = Cast<UUILevelDescription>(GetWidgetFromName(TEXT("UILevelDescriptionWidget")));
	mLevelDescriptionWindow->SetParentWidget(this);
	mOptionsWindow = Cast<UUIOptions>(GetWidgetFromName(TEXT("UIOptionsWidget")));
	mOptionsWindow->SetParentWidget(this);
	mLevelListWindow = Cast<UListView>(GetWidgetFromName(TEXT("LevelList")));
	
	mWindowMap.Add(EWindowType::LevelDescription, mLevelDescriptionWindow);
	mWindowMap.Add(EWindowType::Options, mOptionsWindow);
	mWindowMap.Add(EWindowType::LevelList, mLevelListWindow);

	mLevelListWindow->SetVisibility(ESlateVisibility::Collapsed);
	mLevelDescriptionWindow->SetVisibility(ESlateVisibility::Collapsed);
	mOptionsWindow->SetVisibility(ESlateVisibility::Collapsed);

	//LevelInfoMap 초기화
	InitLevelInfoMap();

	//ListView 초기화
	PopulateLevelList();

	//Delegate 등록
	mLevelSelectionButton->OnClicked.AddDynamic(this, &UUIMainMenu::LevelSelectionClicked);
	mLevelSelectionButton->OnHovered.AddDynamic(this, &UUIMainMenu::LevelSelectionHovered);
	mLevelSelectionButton->OnUnhovered.AddDynamic(this, &UUIMainMenu::LevelSelectionUnHovered);

	mOptionsButton->OnClicked.AddDynamic(this, &UUIMainMenu::OptionsClicked);
	mOptionsButton->OnHovered.AddDynamic(this, &UUIMainMenu::OptionsHovered);
	mOptionsButton->OnUnhovered.AddDynamic(this, &UUIMainMenu::OptionsUnHovered);

	mQuitButton->OnClicked.AddDynamic(this, &UUIMainMenu::QuitClicked);
	mQuitButton->OnHovered.AddDynamic(this, &UUIMainMenu::QuitHovered);
	mQuitButton->OnUnhovered.AddDynamic(this, &UUIMainMenu::QuitUnHovered);

	mLevelListWindow->OnItemClicked().AddUObject(this, &UUIMainMenu::LevelListEntryClicked);
	mLevelListWindow->OnItemIsHoveredChanged().AddUObject(this, &UUIMainMenu::LevelListEntryHoverChanged);
	//mLevelListWindow->OnItemClicked();// .AddDynamic(this, &UUIMainMenu::LevelListEntryClicked);
	//mLevelListWindow->OnItemIsHoveredChanged();

}

void UUIMainMenu::NativeConstruct()
{
	Super::NativeConstruct();

	//Widget이 생성될 때마다 BGM 재생해야 하므로 NativeConstruct에서 수행
	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (!FXManager)
		return;
	mBGMComponent = FXManager->PlayBGM(this, mMainMenuBGM, true);
}

void UUIMainMenu::InitLevelInfoMap()
{
	if (!mLevelDataTable)
		return;

	TArray<FLevelInfo*> Rows;
	mLevelDataTable->GetAllRows<FLevelInfo>(TEXT("LevelInfo"), Rows);

	for (FLevelInfo* Row : Rows)
	{
		FName LevelName = FName(Row->Level.GetAssetName());
		mLevelInfoMap.Add(LevelName, Row);
	}
}

void UUIMainMenu::PopulateLevelList()
{
	for (const TPair<FName, FLevelInfo*>& Pair : mLevelInfoMap)
	{
		ULevelItemData* ItemData = NewObject<ULevelItemData>();
		//List Entry Data와 Map의 Key 일치
		ItemData->LevelName = Pair.Key;
		mLevelListWindow->AddItem(ItemData);
	}
}

void UUIMainMenu::ShowOnlyWindow(EWindowType WindowType)
{
	for (TPair<EWindowType, UWidget*>& Elem : mWindowMap)
	{
		if (Elem.Key != WindowType)
		{
			if (Elem.Key == EWindowType::Options)
			{
				UUIOptions* OptionWindow = Cast<UUIOptions>(Elem.Value);
				OptionWindow->SaveAndCloseOptionUI();
			}
			else
			{
				Elem.Value->SetVisibility(ESlateVisibility::Collapsed);
			}
		}
		else
		{
			Elem.Value->SetVisibility(ESlateVisibility::Visible);
		}
	}
}

void UUIMainMenu::UpdateLevelDescription(FName LevelName)
{
	FLevelInfo** LevelInfo = mLevelInfoMap.Find(LevelName);
	if (LevelInfo)
	{
		mLevelDescriptionWindow->SetInformation(LevelInfo);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[0802] LevelInfo is Invalid"));
	}
	
}

void UUIMainMenu::LevelSelectionClicked()
{
	ShowOnlyWindow(EWindowType::LevelList);
}

void UUIMainMenu::LevelSelectionHovered()
{
	PlayWidgetAnimation(TEXT("LevelSelectionButtonScale"));
	PlayWidgetAnimation(TEXT("LevelSelectionButtonAlpha"));
}

void UUIMainMenu::LevelSelectionUnHovered()
{
	PlayWidgetAnimation(TEXT("LevelSelectionButtonScale"), 0.0f, 1.0f, false, false, 1);
	PlayWidgetAnimation(TEXT("LevelSelectionButtonAlpha"), 0.0f, 1.0f, false, false, 1);
}

void UUIMainMenu::LevelListEntryClicked(UObject* Item)
{
	ULevelItemData* LevelItem = Cast<ULevelItemData>(Item);
	if (!LevelItem)
		return;

	UpdateLevelDescription(LevelItem->LevelName);
	ShowOnlyWindow(EWindowType::LevelDescription);

	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	FXManager->Play2DSound(this, mButtonClickedSound);
}

void UUIMainMenu::LevelListEntryHoverChanged(UObject* Item, bool bIsHovered)
{
	UUserWidget* Entry = mLevelListWindow->GetEntryWidgetFromItem(Item);
	if (!Entry)
		return;

	ULevelListItemWidget* HoverChangedEntry = Cast<ULevelListItemWidget>(Entry);

	if (bIsHovered)
	{
		HoverChangedEntry->PlayWidgetAnimation(TEXT("ListEntryAlpha"));
		HoverChangedEntry->PlayWidgetAnimation(TEXT("ListEntryScale"));
		UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
		FXManager->Play2DSound(this, mButtonHoveredSound);
	}
	else
	{
		HoverChangedEntry->PlayWidgetAnimation(TEXT("ListEntryAlpha"), 0.0f, 1.0f, false, false, 1);
		HoverChangedEntry->PlayWidgetAnimation(TEXT("ListEntryScale"), 0.0f, 1.0f, false, false, 1);
	}
}

void UUIMainMenu::OptionsClicked()
{
	ShowOnlyWindow(EWindowType::Options);
}

void UUIMainMenu::OptionsHovered()
{
	PlayWidgetAnimation(TEXT("OptionsButtonScale"));
	PlayWidgetAnimation(TEXT("OptionsButtonAlpha"));
}

void UUIMainMenu::OptionsUnHovered()
{
	PlayWidgetAnimation(TEXT("OptionsButtonScale"), 0.0f, 1.0f, false, false, 1);
	PlayWidgetAnimation(TEXT("OptionsButtonAlpha"), 0.0f, 1.0f, false, false, 1);
}

void UUIMainMenu::QuitClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
}

void UUIMainMenu::QuitHovered()
{
	PlayWidgetAnimation(TEXT("QuitButtonScale"));
	PlayWidgetAnimation(TEXT("QuitButtonAlpha"));
}

void UUIMainMenu::QuitUnHovered()
{
	PlayWidgetAnimation(TEXT("QuitButtonScale"), 0.0f, 1.0f, false, false, 1);
	PlayWidgetAnimation(TEXT("QuitButtonAlpha"), 0.0f, 1.0f, false, false, 1);
}
