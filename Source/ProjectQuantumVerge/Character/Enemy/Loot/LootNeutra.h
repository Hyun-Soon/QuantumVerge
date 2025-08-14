// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/Enemy/Loot/LootBase.h"
#include "LootNeutra.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API ALootNeutra : public ALootBase
{
	GENERATED_BODY()
	
public:
	ALootNeutra();
	
protected:
	UPROPERTY(EditAnywhere, Category = "Visual|VFX|Niagara")
	TObjectPtr<UNiagaraComponent>		mNiagaraComponent;

public:
	void Init(FVector TargetLocation, float NewValue = 50.0f);
	virtual void Deactivate() override;
};
