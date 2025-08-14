// Fill out your copyright notice in the Description page of Project Settings.
// Filename: PlayerAttributeSet.h
// Description: GAS 시스템 하위 요소 중 하나. 플레이어의 어트리뷰트를 처리한다
// Author: 현승학
// Date: 2025-07-09
// Related: GameInfo.h, PlayerCharacter.h

#pragma once

#include "BaseAttributeSet.h"
#include "PlayerAttributeSet.generated.h"

/** [Class] 
* 		UPlayerAttributeSet
*  [Description] 
* 		GAS 시스템에서 플레이어 만의 Attribute 를 담당합니다.
*		주로 경험치와 같은 독립적인 부분이 추가 구현됩니다.
*  [Usage]
*		인터페이스 처럼 플레이어에서 이 클래스를 멤버로 할당하여 어트리뷰트로서 사용합니다. */
UCLASS()
class PROJECTQUANTUMVERGE_API UPlayerAttributeSet : public UBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	UPlayerAttributeSet();

protected:
	//// [Var] Level
	//// Description: AttributeData :: 플레이어  Level
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	Level;

	//// [Var] ExpCurrent
	//// Description: AttributeData :: 플레이어  현재 경험치 (레벨 오르면 다시 0 부터)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	ExpCurrent;

	//// [Var] Neutra
	//// Description: AttributeData :: 소모성 재화 1번
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	Neutra;
	
public:
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, Level);
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, ExpCurrent);
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, Neutra);

public:
	void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data);

protected:
	void OnPlayerLevelUp(const FGameplayEffectModCallbackData& Data);

};
