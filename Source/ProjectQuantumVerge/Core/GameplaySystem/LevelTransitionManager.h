// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "GameMode/CombatGameMode.h"
#include "LevelTransitionManager.generated.h"


class UGameplayHUD;
class UEnemySpawnManager;
/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API ULevelTransitionManager : public UObject
{
	GENERATED_BODY()
	
public:
    ULevelTransitionManager();

public:
    // 누적으로 경과된 시간
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float mElapsedTime = 0.f;

public:
    // 레벨 트랜지션 매니저를 준비 시키는 함수
    void Initialize(ULevelProgressionAsset* InAsset);

    // 레벨 시작 시 이걸 호출하게끔 설계합니다
    void StartLevel();

	// 매 프레임마다 호출되는 함수
    void Tick(float DeltaTime);

    // 각 프로그레션 관련 값들을 새로 갱신함
    void UpdateProgressValues(float DeltaTime);

private:
    //레벨의 진행 정보를 담고있는 데이터에셋  BP 로 구현한다.
    UPROPERTY()
    ULevelProgressionAsset*             mProgressionAsset = nullptr;

    // 경과된 시간을 담을 멤버
    float                                         mPhaseElapsedTime = 0.f;

    // 계획상 총 시간 (프로그레션 바 만들 때 사용)
    float                                         mScheduledFullTime = 0.f;

    // 현재 진행 중인 페이즈의 인덱스를 저장할 멤버
    int32                                        mCurrentPhaseIndex = 0;

    // 데이터 에셋에 정의된 프로그래션 총 개수
    int32                                       mProgressionCount = 0;

    float                                       mPhaseRatio = 0.f;
    float                                       mTotalRatio = 0.f;

    UGameplayHUD*                         mMainHUDWidget = nullptr;
   
private:
    
    ///////////////////////////////
    // [몬스터 스폰 매니저에게 전달하는 구역]  시작
    // Author : 승학
    // Date : 2025-07-25
    ///////////////////////////////
public:
    void GetCurrentProgressionAsset(ULevelProgressionAsset*& OutAsset) const;
    ULevelProgressionAsset* GetCurrentProgressionAsset() const;

private:
    void CheckAndTriggerPhase();
    void ApplyMaterialFlag(ELevelPhaseType Phase);
    void PlayPhaseBGM();
    
private:
    void ApplyFreezeTagToAllActors();
    
    ///////////////////////////////
    // [몬스터 스폰 매니저 구역]  시작
    // Author : 승학
    // Date : 2025-07-24
    ///////////////////////////////
    
    //몬스터 스폰 매니저를 들고 있을 멤버
    UPROPERTY()
    UEnemySpawnManager* mEnemySpawnManager = nullptr;
    
private:
    EGameCompletionType                         mGameCompletionType = EGameCompletionType::InProgress;
    bool                                                    bEnteredCompletion = false;

public:
    void SetLevelCompletion(EGameCompletionType CompletionType);
    const EGameCompletionType GetLevelCompletion() const
    {
        return mGameCompletionType;
    }
    void GetLevelCompletion(EGameCompletionType& OutCompletionType)
    {
        OutCompletionType = mGameCompletionType;
    }

public:
    UEnemySpawnManager* GetEnemySpawnManager()
    {
        return mEnemySpawnManager;
    }

public:
    void SetHUDWidget(UGameplayHUD* UUserWidget);
	
    static ULevelTransitionManager* GetLevelTransitionManager(UWorld* World)
    {
        auto* GM = Cast<ACombatGameMode>(UGameplayStatics::GetGameMode(World));
        return GM ? GM->GetLevelTransitionManager() : nullptr;
    }

    void UpdateTimerWidget();

public:
    // 지금은 이놈의 UpdateProgressInfo 에서  스폰 매니저에 넘겨주고 있음 . 아래의 함수는 아직 호출 없는 상태
    void UpdateSpawnManagerProgressInfo(int32 &OutCurrentPhaseIndex, ELevelPhaseType &OutCurrentPhaseType, float &OutElapsedTime, float &OutPhaseElapsedTime, float &OutTotalRatio, float &OutPhaseRatio);

    void GetElapsedTime(float& OutElapsedTime, float& OutTotalRatio);
};
