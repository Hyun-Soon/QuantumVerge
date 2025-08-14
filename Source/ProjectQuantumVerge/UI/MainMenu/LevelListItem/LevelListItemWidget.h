// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "UIInfo.h"
#include "UI/UserWidgetBase.h"
#include "LevelListItemWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API ULevelListItemWidget : public UUserWidgetBase, public IUserObjectListEntry
{
	GENERATED_BODY()
	
public:
	ULevelListItemWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	
protected:
	TObjectPtr<UTextBlock> mLevelName;
};
