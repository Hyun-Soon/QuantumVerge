// Fill out your copyright notice in the Description page of Project Settings.
// Filename: SkillManagerComponent.h
// Description: 스킬을 등록하고 쿨타임마다 어빌리티로 활성화를 시도해주는 클래스
// Author: 현승학
// Date: 2025-07-08
// Related: PlayerAutoSkill.h,  ProjectileTest.h

#pragma once

#include "GameInfo.h"
#include "Components/ActorComponent.h"
#include "SkillManagerComponent.generated.h"

// 업그레이드를 생산하는 중간단계에서 값을 평가하기 위한 구조체 
struct FUpgradeCandidate
{
    FGameplayTag SkillTag;
    ERewardType RewardType;
    ESkillUpgradeType UpgradeType;
};

class UGameplayHUD;

// [Class] SkillManagerComponent
// Description: 자동 반복 스킬 매니저, 보유한 스킬을 쿨다운 마다 Activate 합니다
// Usage: 플레이어에 부착하여 기능을 부여합니다.
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTQUANTUMVERGE_API USkillManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
    USkillManagerComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:

    //데이터에셋, 데이터베이스   구역   ----->
    
    //기본 스킬 (스타터 기술)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DefaultSkill")
    UPlayerSkillData*                                                   mDefaultSkill;
    
    //모든 스킬을 그룹화 한 데이터테이블 주소
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
    UDataTable*                                                         mSkillDataTable;
    
    //데어터테이블 탐색 속도 향상을 위한 캐싱 객체
    TMap<FGameplayTag, UPlayerSkillData*>                mCachedSkillMap;
    
    // <---------   구역 종료
    


    /* ---------------------------------
   ▶ [UPGRADE SKILL] Begin
                Author : 승학
   --------------------------------- */

    TSubclassOf<UGameplayEffect>         mUpgradeSkillEffectClass;
    //// 이 멤버는 태그와 당시 핸들을 재적합니다
    //// 사용처:  특정 이펙트 제거, 갱신, 중복 방지
    //TMap<FGameplayTag, FActiveGameplayEffectHandle>  mSkillUpgradeHandles;

    // 선택된 업그레이드를 적용하여 이펙트에 전달하는 기능을 합니다. 
    // 레벨업 시 선택지는 이 옵션과 연동되어야 하며,
    // 선택된 항목을 바탕으로 Option 을 만들어서 전달해야 합니다.
    void ApplyUpgrade(const FSkillUpgradeOption& Option);

    // 전달받은 스킬 태그의 전달 받은 업그레이드 열거형에 해당하는 업그레이드 횟수를 반환한다.
    float GetUpgradeCount(const FGameplayTag& SkillTag, ESkillUpgradeType UpgradeType) const;
    
    // 이 스킬태그와 그 하위 서브 스킬의 모든 업그레이드 카운트를 반환합니다.
    int32 GetTotalUpgradeCount(const FGameplayTag& SkillTag) const;

    // 태그로 구분하여 특정 스킬의 특정 업그레이드 누적값을 반환합니다
    float GetUpgradeValue(const FGameplayTag& SkillTag, const FGameplayTag& UpgradeTag) const;
    
    // 원본 업그레이드 타입으로 업그레이드 누적값을 반환합니다.  
    float GetUpgradeValue(const FGameplayTag& SkillTag, const ESkillUpgradeType& UpgradeType) const;

    // 해당 스킬태그에 업그레이드된 모든 값을 전달해줍니다
    void GetUpgradeValues(const FGameplayTag& SkillTag, FSkillUpgradeValues& OutValues);

    // GrantedTag 목록을 반환 ( GetUpgradeValue 에서 여기를 통해서 얻어옴)
    TArray<FActiveGameplayEffectHandle> GetActiveEffectsWithGrantedTags(UAbilitySystemComponent* ASC, FGameplayTag Tag);

   /* ---------------------------------
      ◀ [UPGRADE SKILL] End
      --------------------------------- */



    // 스킬 엑티베이션 관련 구역 --------->
    // GameplayHUD 주소 받아두고 다시는 찾기 함수를 호출하지 않도록 하기
    UPROPERTY()
    TObjectPtr<UGameplayHUD>                                                mGameplayHUDWidget;

    //플레이어가 들고 있는 스킬 목록
    UPROPERTY(EditAnywhere)
    //TArray<UPlayerSkillData*> mSkillList;
    //고정형 슬롯 UI 연동에 문제가 있어   TArray 에서 TMap 으로 변경함
    TMap<int32, UPlayerSkillData*>                                           mSkillMap;

    //들고 있을 수 있는 스킬 최대치
    int32                                                                                  mMaxSkillSlot = 5;

    //인스턴스에 안전하게 넘겨주기 위해 큐 캐싱할 목적의 멤버
    TMap<TSubclassOf<UGameplayAbility>, UPlayerSkillData*>   mPendingActivations;
    //  replace 또는 제거시  제거되는 스킬에 대응하는 어빌리티를 기억해야만 올바르게 Clear ability 를  할 수 있음
    
    // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    //TMap<UPlayerSkillData*, FGameplayAbilitySpecHandle>     mSkillSpecMap;
    TMap<int32, FGameplayAbilitySpecHandle>                         mSkillSpecMapByIndex;

private:
    // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    //TMap<UPlayerSkillData*, float> mSkillCooldownTimers;
    TMap<int32, float>                                                              mSkillCooldownTimersByIndex;

public:
    void SetPendingSkillData(UPlayerSkillData* SkillData) 
    {
        mPendingActivations.Add(SkillData->SkillAbilityClass, SkillData);
    }
    //CanActivate 단위에서는 Peek 만해서 정보만 쓴다 const 객체라 대입이 불가하여 어쩔 수가 없음
    UPlayerSkillData* PeekPendingActivation(UClass* AbilityClass) const
    {
        if (mPendingActivations.Contains(AbilityClass))
            return mPendingActivations[AbilityClass];
        return nullptr;
    }
    //주의 반드시 Consume 하여 휘발시켜야 메모리 사용 누적이 없음
    UPlayerSkillData* ConsumePendingSkillData(UClass* AbilityClass) 
    {
        UPlayerSkillData* Result = nullptr;
        if (mPendingActivations.Contains(AbilityClass))
        {
            Result = mPendingActivations[AbilityClass];
            mPendingActivations.Remove(AbilityClass);
        }
        return Result;
    }

    // 2차 발사체 인경우 위치 기억해뒀다가 소모시키면서 전달해줌
private:
    FSecondaryPositionInfo             mPendingSecondaryPosition;

public:
    void SetPendingSecondaryInfo(FSecondaryPositionInfo SecondaryInfo)
    {
        mPendingSecondaryPosition = SecondaryInfo;
    }

    FSecondaryPositionInfo ConsumePendingSecondaryInfo()
    {
        FSecondaryPositionInfo  CachedPos = mPendingSecondaryPosition;

        FSecondaryPositionInfo ResetInfo;
        mPendingSecondaryPosition = ResetInfo;

        return CachedPos;
    }

private:
    void TryActivateSkill(UPlayerSkillData* SkillData);

public:
    bool TryActivateSkill(const FGameplayTag& SkillTag, FSecondaryPositionInfo SecondaryInfo);
    // 스킬 엑티베이션 관련 구역 종료
    //  <----------

    // 레벨 업 시 호출되며 업그레이드 또는 스킬 추가를 결정하는 구조체를 최대 3개 생성한다
public:
    // 건네 받은 스킬데이터의 해당 업그레이드가 업그레이드 가능한지 반환해준다
    bool IsUpgradeAllowed(const UPlayerSkillData* SkillData, const ESkillUpgradeType UpgradeType, float CurrentStack) const;
    
    // 이 스킬이 보유한 스킬 중의 서브로 포함되는지 여부를 반환한다
    bool IsValidSubSkill(const FGameplayTag& Tag) const;

    // 전달 받은 태그가 4번째 레이어인지 여부를 반환한다
    // (기획상 적중지점에서 파생되는 부가 스킬)
    bool IsSubSkillTag(const FGameplayTag& Tag) const;

    // 모든 선택 가능한 선택지 풀을 만든다 
    // (개별 스킬 업그레이드 및 신규 스킬 모두 같은 가중치로 풀에 산입)
    TArray<FUpgradeCandidate> BuildUniformOptionPool();

    // 위 단계를 거쳐 만들어진 풀 안에서 랜덤 선택지를 만들어낸다(요구한 수 만큼)
    // 사실상 이 함수가 직접 호출되는 함수이다. 다른 함수들은 인터페이스로서 내부에서 참조하기 위해 간접 호출한다
    TArray<FSkillUpgradeOption> CreateUpgradeOptions(int32 NumberToGenerate);
    
public:
    // TMap 인 mSkillMap 에서 비어있는 번호를 반환
    int32 FindNextAvailableSlot() const;

    // [Function] AddSkill
    // Description: 스킬을 스킬매니저 리스트에 추가하고 쿨다운 타이머에 등록한다
    // Parameters:
    //     - UPlayerSkillData* NewSkill : 추가할 스킬의 주소
    // Returns: bool - 추가 성공 시 true 반환
    UFUNCTION(BlueprintCallable)
    bool AddSkill(UPlayerSkillData* NewSkill);

    // [Function] ReplaceSkill
    // Description: 스킬을 교체한다 기존 스킬은 리스트와 타이머에서 제거한고 새로운 스킬을 리스트에 추가하고 쿨다운 타이머에 등록한다
    // Parameters:
    //      - int32 Index : 교체할 기존 인덱스
    //      - UPlayerSkillData* NewSkill : 추가할 스킬의 주소
    // Returns: bool - 교체 성공 시 true 반환
    UFUNCTION(BlueprintCallable)
    bool ReplaceSkill(int32 Index, UPlayerSkillData* NewSkill);

    UFUNCTION(BlueprintCallable)
    bool RemoveSkill(int32 Index);

    UFUNCTION(BlueprintCallable)
    UPlayerSkillData* GetSkillByIndex(int32 Index) const;

    UFUNCTION(BlueprintCallable)
    int32 GetSkillCount() const;

    UFUNCTION()
    void InitializeDefaultSkills();

    UPlayerSkillData* FindSkillByClass(TSubclassOf<UGameplayAbility> AbilityClass) const;
    UPlayerSkillData* FindSkillByTag(const FGameplayTag& SkillTag) const;

public:
    // [Function] AddSkillByTag
    // Description: 디버깅 용 콘솔명령 룰 : 원하는 스킬을 즉시 추가합니다
    // Parameters:
    //      - const FString& TagString : 스킬을 구분할 수 있는 식별자
    void AddSkillByTag(const FString& TagString);

    // [개발 및 테스트 툴] 캐시 갱신하기
    // 전체 스킬DB 캐싱하기 RefreshSkillCache 하면 CacheAllSkills 알아서 호출함
    bool IsCacheEmpty();
    void RefreshSkillCache();
    void CacheAllSkills();

    // [개발 및 테스트 툴] 콘솔 명령으로 호출됨  - 캐시에서 Tag로 스킬 찾기
    UPlayerSkillData* FindSkillInCache(const FGameplayTag& SkillTag) const;

};
