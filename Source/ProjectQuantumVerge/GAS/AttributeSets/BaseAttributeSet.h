// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "AttributeSet.h"
#include "BaseAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UBaseAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	

protected:
	// [Var] mHP
	// Description: 현재 체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	HP;

	// [Var] mHPMax
	// Description: 최대 체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	HPMax;

	// [Var] BaseSpeed
	// Description: 기반 속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	BaseSpeed;

	// [Var] BaseDamage
	// Description: 기반 데미지
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	BaseDamage;

	// [Var] StunThreshold
	// Description: 스턴 임계값 . 0 이하일때 스턴이 되는 설정
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	StunThreshold;

	// [Var] StunThreshold
	// Description: 혼란 임계값 . 0 이하일때 혼란이 되는 설정
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	ConfuseThreshold;

	// [Var] BurnScale
	// Description: 점화된 강도. (데미지를 입는 것은 아니며 확장 가능한 특수한 효과를 위해 미리 설정)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	BurnScale;

public:
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, HP);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, HPMax);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, BaseSpeed);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, BaseDamage);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, StunThreshold);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, ConfuseThreshold);
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, BurnScale);

public:
	//엔진 함수 재정의 :: 이 곳은 계산 직후 반응을 처리합니다 (사망 체크 / 피격 이펙트 등)
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data);

protected:
	virtual void ClampHP();
	//virtual void HandleDeath(AActor* OwnerActor);

	virtual void UpdateHPBar(AActor* OwnerActor);
	virtual void UpdateFCTWidget(const FGameplayEffectModCallbackData& Data, AActor* OwnerActor);
};
