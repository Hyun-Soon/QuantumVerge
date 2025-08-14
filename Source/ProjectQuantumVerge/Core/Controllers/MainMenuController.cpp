// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuController.h"
#include "UI/MainMenu/UIMainMenu.h"

AMainMenuController::AMainMenuController()
{
	static ConstructorHelpers::FClassFinder<UUserWidget> MainMenu(TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UI/Widgets/MainMenu/UIMainMenuWidget.UIMainMenuWidget_C'"));
	if (MainMenu.Succeeded())
		mMainMenuWidgetClass = MainMenu.Class;
}

void AMainMenuController::BeginPlay()
{
	Super::BeginPlay();

	bShowMouseCursor = true;

	FInputModeUIOnly InputMode;

	SetInputMode(InputMode);

	if (IsValid(mMainMenuWidgetClass))
	{
		mMainMenuWidget = CreateWidget<UUIMainMenu>(GetWorld(),
			mMainMenuWidgetClass);

		if (IsValid(mMainMenuWidget))
		{
			UE_LOG(LogTemp, Warning, TEXT("[0718] MainMenuWidget AddToViewport"));
			mMainMenuWidget->AddToViewport();
		}
	}
}
