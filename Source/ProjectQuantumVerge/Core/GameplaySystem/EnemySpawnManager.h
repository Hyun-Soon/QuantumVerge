// Fill out your copyright notice in the Description page of Project Settings.
// Filename: EnemySpawnManager.h
// Description: 몬스터를 계획된 스케줄에 따라 자동으로 스폰 시켜준다
// Author: 현승학
// Date: 2025-07-23
// Related: LevelTransitionManager.h

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "EnemySpawnManager.generated.h"


USTRUCT()
struct FActiveSpawnCounter
{
    GENERATED_BODY()

    TSubclassOf<AEnemyBase> EnemyClass;
    int32       CurrentCount = 0;
    int32       TargetCount = 0;
};

USTRUCT()
struct FActiveSpawnGroup
{
    GENERATED_BODY()

    TArray<FActiveSpawnCounter> SpawnCounter;
};


class ULevelTransitionManager;
class UGameplayHUD;

// [Class] UEnemySpawnManager
// Description: 몬스터를 트랜지션과 계획표에 맞추어 스폰시켜주는 매니저
// Usage: 레벨 트랜지션 생성 후 스폰매니저가 생성됩니다. 이후 레벨 트랜지션의 매 틱마다 이 클래스의 틱을 호출해주고 타임라인값을 전달받습니다.
UCLASS()
class PROJECTQUANTUMVERGE_API UEnemySpawnManager : public UObject
{
	GENERATED_BODY()
public:
    UEnemySpawnManager();
	
public:
    // 틱마다 프로그레션 매니저로부터 진행 정보를 받아 갱신한다
	void Tick(float DeltaTime);

	// 스폰에 필요한 전과정을 하나씩 거치면서 스폰을 시도함.
	void TrySpawnEnemies();

	// TransitionManager 로 부터 초기 데이터를 전달 받음
	void Initialize(ULevelTransitionManager* TransitionManager, APlayerController* PC, float ScheduledPhaseLength);

private:
    // 에너미 클래스 별 수량을 관리하기 위한 멤버
    //TMap<TSubclassOf<AEnemyBase>, FSpawnCounter>    mActiveSpawnCounters;
    TMap<int32, FActiveSpawnGroup>                                        mActiveSpawnCounters;

    ///////////////////////////////
    // [트랜지션매니저로부터 받아올 멤버]  시작
    // Author : 승학
    // Date : 2025-07-24
    ///////////////////////////////

    //화면 밖으로부터 스폰 범위                                
    float                                                                        mSpawnRadius = 1050.0f;
    // 스폰 대기할 시간
    float                                                                        mSpawnInterval = 1.0f;
    // 마지막에 스폰 계산한 시간
    float                                                                        mElapsedTimeLastSpawn = 0.f;

public:
    // 현재 스폰 타이밍 계산용 변수들
    ELevelPhaseType                                                      mCurrentPhaseType = ELevelPhaseType::LevelStart;
    int32                                                                       mCurrentPhaseIndex = 0;
    float                                                                        mElapsedTime = 0.0f;
    float                                                                        mPhaseElapsedTime = 0.0f;
    float                                                                        mTotalRatio = 0.0f;
    float                                                                        mPhaseRatio = 0.0f;

    // 초기화때 설정하면 끝날 때 까지 바꿀일이 없음
    float                                                                        mScheduledFullTime = 0.0f;
    int32                                                                        mScheduledPhase = 0;
    
private:
    // 트랜지션 타이밍 테이블
    ULevelProgressionAsset*                                             mProgressionAsset = nullptr;

    // 외부 참조
    ULevelTransitionManager*                                          mLevelTransitionManager = nullptr;
    APlayerController*                                                      mPlayerController = nullptr;


 //디버그 출력용 스트링
    private:
    #if WITH_EDITOR
        FString                     mDebugString;
        UGameplayHUD*       mGameplayHUD;
    #endif
    
    public:
        void SetGameplayHUD(UGameplayHUD* HUD)
        {
    #if WITH_EDITOR
            mGameplayHUD = HUD;
    #endif
        }


public:
    // 레벨 트랜지션 매니저로부터 시간정보를 업데이트 함
    void UpdateTimeFromTransition(int32 CurrentPhaseIndex, ELevelPhaseType CurrentPhaseType,  float ElapsedTime, float PhaseElapsedTime, float TotalRatio, float PhaseRatio);

    // 스폰할 몬스터를 결정함
    const TArray<FEnemySpawnInfo>* SelectEnemyToSpawn()  const;

    // 스크린스페이스 밖에ㅐ서 스폰위치를 결정해줌
    FVector DetermineSpawnLocationOutsideViewport();

    // 스폰 시킬 수량을 결정함
    int32 CalculateSpawnCount(const FEnemySpawnInfo& Info, float PhaseRatio);

    // 위에서 산출한 값을 기반으로 스폰을 수행함
    bool SpawnEnemyAtLocation(TSubclassOf<AEnemyBase> EnemyClass, const FVector& Location);

    // 외부에서 접근가능하게 인터페이스 제공하기
    const FActiveSpawnCounter& GetSpawnCounter(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass) const;

    // const 아니라 값조작에 노출이 있어 위험한데 일단 급한대로 만듦..ㅎ;;;
    FActiveSpawnCounter& GetSpawnCounter(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass);

    // 에너미 스폰 시 동시 처리 (수량증가 등 -> 일단 카운터증가)
    void NotifyEnemySpawned(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass);

    // 에너미 제거 시 동시 처리 (수량감소 등 -> 일단 카운터증가)
    void NotifyEnemyDestroyed(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass);


    // DevUI 에 스폰 정보 출력
private:
    void DevLogSpawnStatsCurrentPhase();
};
