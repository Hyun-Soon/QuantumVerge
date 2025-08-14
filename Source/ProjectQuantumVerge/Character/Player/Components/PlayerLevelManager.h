// Fill out your copyright notice in the Description page of Project Settings.
// Filename: UPlayerLevelManager.h
// Description: 플레이어 의 레벨업을 담당하는 클래스
// Author: 현승학
// Date: 2025-07-17
// Related: PlayerCharacter.h, CExpCalculator.h, GameplayEffectExpPickup.h, GameplayEffectLevelUp.h

#pragma once

#include "GameInfo.h"
#include "Components/ActorComponent.h"
#include "PlayerLevelManager.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTQUANTUMVERGE_API UPlayerLevelManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerLevelManager();

	private:
		// 이펙트가 다음프레임에 게산되기 때문에 한프레임안에 모든 레벨업을 처리할 수 없음. 
		// 따라서 이 변수에 저장시켰다가 레벨업을할 경험치가 존재하면 계속해서 레벨업을 시킬 것임.
	float			 mDeltaExp = 0.f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	void OnExpChanged(const FOnAttributeChangeData& Data);
	void LevelUp(UAbilitySystemComponent* ASC);
	void ApplyDeltaExpToAttribute(UAbilitySystemComponent* ASC, float DeltaExp);
};
