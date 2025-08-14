// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelListItemWidget.h"
#include "LevelItemData.h"

ULevelListItemWidget::ULevelListItemWidget(const FObjectInitializer& ObjectInitializer)
	: UUserWidgetBase(ObjectInitializer)
{
}

void ULevelListItemWidget::NativeOnInitialized()
{
	mLevelName = Cast<UTextBlock>(GetWidgetFromName(TEXT("LevelName")));
}

void ULevelListItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	if (ULevelItemData* LevelData = Cast<ULevelItemData>(ListItemObject))
	{
		mLevelName->SetText(FText::FromName(LevelData->LevelName));
	}
}
