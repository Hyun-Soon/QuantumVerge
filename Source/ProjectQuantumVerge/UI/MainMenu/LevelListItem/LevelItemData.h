// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "UIInfo.h"
#include "UObject/NoExportTypes.h"
#include "LevelItemData.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTQUANTUMVERGE_API ULevelItemData : public UObject
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName LevelName;

    /*UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Difficulty;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Description;*/
	
};
