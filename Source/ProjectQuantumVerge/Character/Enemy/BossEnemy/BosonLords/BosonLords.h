// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/Enemy/EnemyBase.h"
#include "BosonLords.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API ABosonLords : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	ABosonLords();

protected:
	virtual void BeginPlay() override;
};
