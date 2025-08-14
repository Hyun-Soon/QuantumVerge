// Fill out your copyright notice in the Description page of Project Settings.
// Filename: PlayerAutoSkill.h
// Description: 자동 반복하는 스킬의 어빌리티 클래스. 
// Author: 현승학
// Date: 2025-07-11
// Related: PlayerAbilityBase.h

#pragma once

#include "PlayerAbilityBase.h"
#include "PlayerAutoSkill.generated.h"

// [Class] UPlayerAutoSkill
// Description: 스킬 로직을 처리합니다. 게임플레이 태그 기반 처리, 데미지나 상태효과 처리(GE) 등을 합니다 
// Usage: 스킬 매니저가  쿨타임에 의해 반복 시키면 여기서 로직을 처리하게 됩니다 
UCLASS()
class PROJECTQUANTUMVERGE_API UPlayerAutoSkill : public UPlayerAbilityBase
{
	GENERATED_BODY()
	
public:
	UPlayerAutoSkill();
    

    // [Var] mRuntimeSkillData
    // Description:  자신의 인스턴스가 어떤 스킬을 사용해야하는지 기억하기 위함. 런타임안에서 관리되게끔 잘 해야 한다.
    // CanActivateAbility 에서   스킬매니저에 캐싱된  데이터를 받아두게 한다

protected:
    UPROPERTY()
    UPlayerSkillData* mRuntimeSkillData;
    void SetRuntimeSkillData(UPlayerSkillData* SkillData)
    {
        mRuntimeSkillData = SkillData;
    }

    FSecondaryPositionInfo  mSecondaryPosotionInfos;

public:
    // --------------------------------------
    //	CanActivateAbility
    // --------------------------------------

    /** Returns true if this ability can be activated right now. Has no side effects */
    // 재정의  ---> TryActivate 호출하면 먼저 여기로 들어오기 떄문에 여기서 스킬 사용가능한지 체크하고 true/false  리턴하는 설계입니다 그것에 따라서 ActivateAbility 로 넘어가느냐가 결정됩니다
    virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const;

    

    virtual void ActivateAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;


private:
    // ActivateAbility 과정 중간에 호출하는 함수로
    //스킬이 만약 일반 Projectile 타입이면 여기서 만들어내고 다시 복귀한다
    // 엑티베이트 쪽 코드가 길어져서 기능적으로 분리한 거라 보시면 됩니다
    bool ActivateProjectileAbility(UPlayerSkillData* SkillData, AActor* OwnerActor);
};
