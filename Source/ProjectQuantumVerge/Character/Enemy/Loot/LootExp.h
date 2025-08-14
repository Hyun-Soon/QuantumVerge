// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/Enemy/Loot/LootBase.h"
#include "LootExp.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API ALootExp : public ALootBase
{
	GENERATED_BODY()
	
public:
	ALootExp();
	
public:
	virtual void Tick(float DeltaTime) override;
	
	bool				bYawIncreasing = true;
	//TObjectPtr<URotatingMovementComponent>		mRotatorComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraComponent>		mNiagaraComponent;

private:
	UMaterialInstanceDynamic*				mDynamicMtrl;

public:
	void Init(FVector TargetLocation, float ExpValue = 300.0f, FLinearColor Color = FLinearColor(0.000000f, 0.437956f, 1.000000f, 1.000000f));
	virtual void Deactivate() override;
};
