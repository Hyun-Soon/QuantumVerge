// Fill out your copyright notice in the Description page of Project Settings.
// Filename: PlayerAnimInstance.h
// Description: 플레이어 케릭터의 애니메이션 인스턴스
// Author: 현승학
// Date: 2025-07-08
// Related: PlayerCharacter.h

#pragma once

#include "GameInfo.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"

/**
 *  간단한 테스트용 플레이어 애님인스턴스
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(BlueprintReadOnly)
	EPlayerAnim		mPlayerAnim = EPlayerAnim::IdleGround;

public:
	UPlayerAnimInstance();

	// Executed when begin play is called on the owning component
	virtual void NativeBeginPlay();
	
	void SetPlayerAnim(EPlayerAnim NewAnim)
	{
		mPlayerAnim = NewAnim;
	}
};
