// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameplayEffect.h"
#include "EnemyAttributeSet.h"
#include "PlayerAttributeSet.h"
#include "GameplayEffectBase.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectBase : public UGameplayEffect
{
	GENERATED_BODY()
	
public:
	/**
	 * Receive a notify that this GameplayEffect has been applied (this GE is either previously added to the container or executed in such cases).
	 * However, this also encompasses cases where a GE was added to a container previously and then applied again to 'stack'.  It does not happen for periodic executions of a duration GE.
	 */

	// 자동 호출 되지 않아서 폐기합니다 ---> PostGameplayEffectExecute 로 대체하기로
	void OnApplied(FActiveGameplayEffectsContainer& ActiveGEContainer, FGameplayEffectSpec& GESpec, FPredictionKey& PredictionKey) const;

	///** Returns all tags that this GE *has* and *does not* grant to any Actor. */
	//const FGameplayTagContainer& GetAssetTags() const { return CachedAssetTags; }

	///** Returns all tags granted to the Target Actor of this gameplay effect. That is to say: If this GE is applied to an Actor, they get these tags. */
	//const FGameplayTagContainer& GetGrantedTags() const { return CachedGrantedTags; }
	///** Returns all blocking ability tags granted by this gameplay effect definition. Blocking tags means the target will not be able to execute an ability with this asset tag. */
	//const FGameplayTagContainer& GetBlockedAbilityTags() const { return CachedBlockedAbilityTags; }

	///** Returns the maximum stack size for this gameplay effect */
	//int32 GetStackLimitCount() const;

	///** Returns the stack expiration policy for this gameplay effect */
	//EGameplayEffectStackingExpirationPolicy GetStackExpirationPolicy() const;

protected:
	void ShowFloatingCombatText(const FString& CombatText, AActor* TargetActor) const;
	
};
