// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayEffectLibrary.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UGameplayEffectLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	static void ApplyDebuffEffect(
		AActor* SourceActor,
		AActor* TargetActor,
		TSubclassOf<UGameplayEffect> DebuffEffectClass,
		float Duration = 0.0f,
		float Ratio = 0.0f,
		float Damage = 0.0f);

	static void ApplyDamageEffect(
		AActor* SourceActor,
		AActor* TargetActor,
		TSubclassOf<UGameplayEffect> DamageEffectClass,
		float DamageAmount = 0.0f);

	static void ApplyRecoverEffect(AActor* SourceActor,
		AActor* TargetActor,
		TSubclassOf<UGameplayEffect> DebuffEffectClass,
		float Duration = 0.0f,
		float Ratio = 0.0f,
		float Damage = 0.0f
	);
};

