// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GAS/Abilities/Enemy/EnemyAbilityBase/EnemyAbilityBase.h"
#include "EnemyInstantSlowAuraAbility.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyInstantSlowAuraAbility : public UEnemyAbilityBase
{
	GENERATED_BODY()
	
public:
	UEnemyInstantSlowAuraAbility();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION()
	void DebuffSlowInstant(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void RecoverSlowInstant(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

public:
	virtual void Release() override;

protected:
	UPROPERTY()
	UMaterialInstanceDynamic* mAuraDecalMID = nullptr;

	UPROPERTY(EditDefaultsOnly)
	UMaterialInterface* mAuraDecalMat = nullptr;

	UPROPERTY()
	UDecalComponent* mAuraDecalComp = nullptr;

	TObjectPtr<UNiagaraSystem> mNiagaraSys;

	TObjectPtr<UMaterialInstance> mAuraMaterial;

	TObjectPtr<UStaticMesh> mSphereMesh;
};
