// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FXOptionSaveGame.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UFXOptionSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UFXOptionSaveGame();

public:
	UPROPERTY(VisibleAnywhere, Category = "FXSetting")
	float mBGMMultiplier;
	UPROPERTY(VisibleAnywhere, Category = "FXSetting")
	float mSFXMultiplier;

	UPROPERTY(VisibleAnywhere, Category = "FXSetting")
	bool bIsEnabledVFX;
	UPROPERTY(VisibleAnywhere, Category = "FXSetting")
	bool bIsEnabledDamageDisplay;
};
