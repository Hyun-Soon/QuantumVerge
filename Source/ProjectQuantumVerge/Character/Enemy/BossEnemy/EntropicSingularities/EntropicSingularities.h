// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/Enemy/EnemyBase.h"
#include "EntropicSingularities.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API AEntropicSingularities : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AEntropicSingularities();
	
protected:
	virtual void BeginPlay() override;

};
