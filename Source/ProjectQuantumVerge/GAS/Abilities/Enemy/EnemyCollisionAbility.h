// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Abilities/GameplayAbility.h"
#include "EnemyCollisionAbility.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyCollisionAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UEnemyCollisionAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
};
