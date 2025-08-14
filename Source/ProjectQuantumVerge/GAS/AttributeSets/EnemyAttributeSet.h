// Filename: EnemyAttributeSet.h
// Description: GAS 시스템 하위 요소 중 하나. Enemy(Monster)의 어트리뷰트를 처리한다
// Author: 임현순
// Date: 2025-07-09
// Related: GameInfo.h, EnemyBase.h

#pragma once

#include "BaseAttributeSet.h"
#include "EnemyAttributeSet.generated.h"

// [Class] UEnemyAttributeSet
// Description: GAS에서 Enemy의 정보를 담당하는 클래스
// Usage: EnemyBase 클래스에서 Interface를 다중 상속받아, 멤버 변수로 Attribute 저장
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyAttributeSet : public UBaseAttributeSet
{
	GENERATED_BODY()
	
public:
	UEnemyAttributeSet();


public:
	ATTRIBUTE_ACCESSORS(UEnemyAttributeSet, Radius);
	ATTRIBUTE_ACCESSORS(UEnemyAttributeSet, Cooldown);
	ATTRIBUTE_ACCESSORS(UEnemyAttributeSet, SkillCoef);
	ATTRIBUTE_ACCESSORS(UEnemyAttributeSet, AttackRange);


protected:
	// [Var] Radius
	// Description: Enemy의 반지름
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	Radius;

	// [Var] Cooldown
	// Description: Enemy의 Ability 쿨다운
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData	Cooldown;

	// [Var] SkillCoef
	// Description: Enemy의 스킬 계수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData SkillCoef;

	// [Var] AttackRange
	// Description: Enemy의 공격 범위
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayAttributeData AttackRange;

public:
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
};
