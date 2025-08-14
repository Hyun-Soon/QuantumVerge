// Filename: EnemyAbilityBase.h
// Description: Enemy Ability의 기반이 되는 클래스
// Author: 임현순
// Date: 2025-07-16
// Related: UGameplayAbility

#pragma once

#include "GameInfo.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/OverlapResult.h"
#include "Character/Player/PlayerCharacter.h"
#include "GameplayEffectLibrary.h"
#include "EnemyAbilityBase.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API UEnemyAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UEnemyAbilityBase();

protected:
	// [Struct] CachedAbilityData
	// Description: EndAbility 호출에 필요한 인자를 저장하는 구조체
	struct CachedAbilityData
	{
		FGameplayAbilitySpecHandle CachedHandle;
		const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;
		FGameplayAbilityActivationInfo CachedActivationInfo;
	};

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle
		, const FGameplayAbilityActorInfo* ActorInfo
		, const FGameplayAbilityActivationInfo ActivationInfo
		, const FGameplayEventData* TriggerEventData) override;

	// [Function] DetectPlayerByOverlap
	// Description: Player 전용 채널로 Overlap 감지
	// Parameters:
	//     - DetectLocation : Overlap 실행 좌표
	//	   - DetectRange : Overlap 범위
	// Returns: bool -> 플레이어 감지 결과
	bool DetectPlayerByOverlap(FVector DetectLocation, float DetectRange);

public:
	// [Function] Release
	// Description: 정리해야 할 리소스 해제 후, EndAbility 호출
	// Parameters: 없음
	// Returns: void
	virtual void Release();
	
protected:
	// [Var] mOwnerEnemy
	// Description: Ability 가지고 있는 Enemy. 
	// Enemy에서 AbilityInstance 정보를 받기 전에 EndPlay()가 호출되어버리는 상황을 대비하기 위해 TWeakObjectPtr 사용.
	TWeakObjectPtr<class AEnemyBase> mOwnerEnemy;

	// [Var] mTimerHandle
	// Description: 스킬 로직 등록용 타이머
	FTimerHandle		mTimerHandle;

	float				mCooldown = 0.0f;
	float				mSkillCoef = 0.0f;
	float				mAttackRange = 0.0f;
	
	FTimerHandle mTeleportAbilityTimer;
	// [Var] mAbilityData
	// Description: EndAbility를 Enemy 액터의 생명주기에 맞춰 호출하기 위해 저장해놓은 데이터
	CachedAbilityData	mAbilityData;
};
