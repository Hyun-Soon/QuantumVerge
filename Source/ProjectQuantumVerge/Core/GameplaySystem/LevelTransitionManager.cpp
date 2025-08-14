// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplaySystem/LevelTransitionManager.h"
#include "Player/PlayerCharacter.h"
#include "HUD/GameplayHUD.h"
#include "EnemySpawnManager.h"
#include "FXManagerSubsystem.h"

// LevelTransitionManager.cpp

ULevelTransitionManager::ULevelTransitionManager()
{
    
}

// 트랜지션 수행에 필요한 값 초기화하여 준비함
void ULevelTransitionManager::Initialize(ULevelProgressionAsset* InAsset)
{
    //Initialize(Asset);
    // 여기서 데이터 에셋으로부터 데이터를 받고 셋업을 한다.

    // 값 시작점으로 초기화
    mProgressionAsset = InAsset;
    mElapsedTime = 0.f;
    mPhaseElapsedTime = 0.f;
    mCurrentPhaseIndex = 0;
    mPhaseRatio = 0.f;
    mTotalRatio = 0.f;

    mScheduledFullTime = 0.f;

    // 스타트 점인 0 번과   종료지점 마지막번호가 있기 때문에 -1 해줘야 정상적인 개수 반환이 가능함
    mProgressionCount = mProgressionAsset->PhaseSequence.Num();

    mGameCompletionType = EGameCompletionType::InProgress;

    // Index 해석   
    // 데이터 만들때 0번 배열은 NextPhaseTriggerTime 을 0.00 으로 만들거라서 
    // 보통은 0 되자마자 바로 넘어감  또는 재생하고싶은 트랜지션 애니메이션 엔트리가 있다면 그 만큼 짧은 초단위를 배정할 수는 있을것임
    // 0 시작 
    // 1 페이즈1
    // 2 페이즈2
    // 3 페이즈3
    // 4 페이즈4
    // ...
    // LAST 게임오버
    // 총 허용 시간을 마지막 트리거 시간으로 설정
    // 기획상 마지막 배열의 NextPhaseTriggerTime 은 게임 오버 분기를 결정하는 타이머임.
    int32 LongestTime= 0;

    if(mProgressionCount > 0)
    {
        const TArray<FLevelPhaseData>& Sequences =  mProgressionAsset->PhaseSequence;
        for (auto& Sequence : Sequences)
        {
            LongestTime = FMath::Max(Sequence.NextPhaseTriggerTime, LongestTime);
        }
        mScheduledFullTime = LongestTime;
    }

    //위젯에 정보 업데이트 시도
    UpdateTimerWidget();

    UE_LOG(LogTemp, Warning, TEXT("ULevelTransitionManager  ::  Initialized!!"));
    
}

void ULevelTransitionManager::StartLevel()
{
    //몬스터 스폰 매니저를 생성하고 초기화한다. 동시에 위치 기억시킴
    mEnemySpawnManager = NewObject<UEnemySpawnManager>(this, UEnemySpawnManager::StaticClass());

    if (mEnemySpawnManager)
    {
        mEnemySpawnManager->Initialize(this, UGameplayStatics::GetPlayerController(GetWorld(), 0), mScheduledFullTime);

#if WITH_EDITOR
        //mEnemySpawnManager->SetGameplayHUD(mMainHUDWidget);
#endif
    }
}

void ULevelTransitionManager::Tick(float DeltaTime)
{
    if (!mProgressionAsset)
        return;

    // 게임이 종료된 경우 틱 중단
    switch (mGameCompletionType)
    {
    case EGameCompletionType::InProgress:
        break;
    case EGameCompletionType::Completed:
    case EGameCompletionType::Failed:
        if (!bEnteredCompletion)
        {
            bEnteredCompletion = true;
            // 모든 엑터 틱 비활성화
            ApplyFreezeTagToAllActors();
            mMainHUDWidget->PlayWinAnimation();
        }
        return;
    }

    // 진행과 관련된 모든 값 갱신하기  (누적시간, 진행률 등 )
    UpdateProgressValues(DeltaTime);

    // 페이즈 변경을 체크하고 변경시키기
    CheckAndTriggerPhase();

    UpdateTimerWidget();


    // ---->   스폰 매니저에게도 값 넘겨주기
    const FLevelPhaseData& ThisPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

    if (mEnemySpawnManager)
    {
        mEnemySpawnManager->UpdateTimeFromTransition(mCurrentPhaseIndex, ThisPhase.PhaseType, mElapsedTime, mPhaseElapsedTime, mTotalRatio, mPhaseRatio);

        // 스폰 매니저도 프레임 마다 계산을 수행할 수 있도록 수동으로 호출한다
        mEnemySpawnManager->Tick(DeltaTime);
    }

   // UE_LOG(LogTemp, Warning, TEXT("ULevelTransitionManager :: elapsedTime [%0.4f]  / TotalElapsed [%0.4f]"), mPhaseElapsedTime, mElapsedTime);
}

void ULevelTransitionManager::UpdateProgressValues(float DeltaTime)
{
    // 여기서 구하고자 하는 값들
    // 총 경과 시간
    // 페이즈 경과 시간
    // 총 경과율
    // 페이즈 경과율 

    mElapsedTime += DeltaTime;
    mPhaseElapsedTime += DeltaTime;

    // 총 경과율 구함
    mTotalRatio = mElapsedTime / mScheduledFullTime;
    mTotalRatio = FMath::Clamp(mTotalRatio, 0.f, 1.0f);

    // 총 진행률 1.0 -> 실패 
    if (mTotalRatio == 1.0f)
    {
        SetLevelCompletion(EGameCompletionType::Failed);
    }

    // 마지막 도달 시, 코드 중단
    if (mCurrentPhaseIndex >= mProgressionCount - 1)
    {
     
        return;
    }

    // 초기화 이후 틱부터 실행 (다음 이전 페이즈 정보가 존재해야만 문제 없이 계산할 수 있음)
    // mCurrentPhaseIndex 는 다음 페이즈를 가리키고 있음. 오해 하면 안댐.. 
    // 0으로 시작하여 바로 1번째 페이즈(배열 상 0번) 을 작동시키고 1이되어 다음 페이즈를 계산하도록 수행함
    if (mCurrentPhaseIndex == 0)
    {
        const FLevelPhaseData& ThisPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];
        mPhaseRatio = FMath::Clamp(mPhaseElapsedTime / ThisPhase.NextPhaseTriggerTime, 0.0f, 1.0f);
    }

    if (mCurrentPhaseIndex > 0)
    {
        const FLevelPhaseData& PrevPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex - 1];
        const FLevelPhaseData& ThisPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

        // 이 단계 진행률 구함   -> 페이즈 경과시간 / (현재 페이즈의 진행해야 할 총 시간)
        mPhaseRatio= FMath::Clamp(mPhaseElapsedTime / (ThisPhase.NextPhaseTriggerTime - PrevPhase.NextPhaseTriggerTime), 0.0f, 1.0f);

    }
}

void ULevelTransitionManager::GetCurrentProgressionAsset(ULevelProgressionAsset*& OutAsset) const
{
    if (!mProgressionAsset)
        OutAsset = nullptr;

    OutAsset = mProgressionAsset;
}

ULevelProgressionAsset* ULevelTransitionManager::GetCurrentProgressionAsset() const
{
    if (!mProgressionAsset)
        return nullptr;

        return mProgressionAsset;
}

// 다음 페이즈를 트리거한다
void ULevelTransitionManager::CheckAndTriggerPhase()
{

    // 1. 현재 페이즈가 마지막 페이즈면 실패 했는지 체크
    if (mCurrentPhaseIndex >= mProgressionCount -1)
    {
        // 마지막 페이즈 시간 초과 시 
        if (mElapsedTime >= mScheduledFullTime)
        {
            // a. 실패 시 처리할 코드 들  (MainHUD 페이드 아웃 호출)
            mMainHUDWidget->PlayFailAnimation();
            // b. 절망적인 실패 문구 가운데 등장시키기 (이 UI 내부에서 애니메이션 다 재생시킨 후 나가기 버튼 출력)
            
            return;
        }
        // 마지막 페이즈 시간 아직 남았다면 그냥 반환 (페이즈 전환도 필요 없고 다음페이즈 계산 할 필요 없음
        
            return;
    }


    // 2. 마지막 페이즈가 아니라면 실행
    // 넘기기 이전 페이즈 캐싱
    const FLevelPhaseData& CurrentPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

    // a. 다음 페이즈 요구 시간에 도달했으면 페이즈 전환
    if (mElapsedTime >= CurrentPhase.NextPhaseTriggerTime)
    {
        // PhaseType에 따라 다른 로직도 트리거 가능
        // a.1. 페이즈 인덱스 다음으로 넘어가기
        mCurrentPhaseIndex++;

        // 넘긴 후 페이즈
        const FLevelPhaseData& NextPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

        // a.2. 넘어간 페이즈로 머티리얼 트랜지션 코드 넘기기 (머티리얼 트랜지션 이펙트수행 )
        ApplyMaterialFlag(mProgressionAsset->PhaseSequence[mCurrentPhaseIndex].PhaseType);
        
        UE_LOG(LogTemp, Warning, TEXT("Phase Translated to [%d]"), mCurrentPhaseIndex);
        
        // 다음페이즈 구분별로 특정한 처리를 원한다면
        switch (NextPhase.PhaseType)
        {
        case ELevelPhaseType::Phase1:
            break;
        case ELevelPhaseType::Phase2:
            break;
        case ELevelPhaseType::Phase3:
            break;
        case ELevelPhaseType::Phase4:
            break;
        case ELevelPhaseType::Failed:
            break;
        default:
            break;
        }

        // 페이즈 단위 경과시간 초기화
        mPhaseElapsedTime = 0.0f;        

        // 사운드 재생
        PlayPhaseBGM();
        
    }
}

void ULevelTransitionManager::ApplyMaterialFlag(ELevelPhaseType Phase)
{
    //if (!mProgressionAsset) 
    //   return;

    // 현재 페이즈 정보 얻기
    //const FLevelPhaseData& PhaseData = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

    // 케릭터의 바닥 메쉬를 통제합니다
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (APawn* MainPlayer = PC->GetPawn())
        {
            if (APlayerCharacter* CustomPlayer = Cast<APlayerCharacter>(MainPlayer))
            {
                float EnumToFloat = static_cast<float>(Phase);

                // 1. 단계 트리거
                CustomPlayer->SetLevelTransition(EnumToFloat);
                
            }
        }
    }
}

void ULevelTransitionManager::PlayPhaseBGM()
{
    if (mCurrentPhaseIndex >= mProgressionAsset->PhaseSequence.Num() - 1)
        return;

    const FLevelPhaseData& CurrentPhaseData = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

    if (!CurrentPhaseData.PhaseBGM.IsNull())
    {
        if (GetWorld())
        {
            UFXManagerSubsystem* FXManager = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UFXManagerSubsystem>();
            if (!FXManager)
                return;
            
            FXManager->PlayBGM(GetWorld(), CurrentPhaseData.PhaseBGM, true);
        }
    }
}

void ULevelTransitionManager::ApplyFreezeTagToAllActors()
{
    FGameplayTag FreezeTag = FGameplayTag::RequestGameplayTag("System.Freeze");

    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        if (UAbilitySystemComponent* ASC = It->FindComponentByClass<UAbilitySystemComponent>())
        {
            // 선택적 필터링 조건
            if (HasAnyTagWithParent(ASC->GetOwnedGameplayTags(), TAG_FREEZEABLE("")))
            {
                ASC->AddLooseGameplayTag(FreezeTag);
            }
        }
    }
}

void ULevelTransitionManager::SetLevelCompletion(EGameCompletionType CompletionType)
{
    mGameCompletionType = CompletionType;
}

void ULevelTransitionManager::SetHUDWidget(UGameplayHUD* Widget)
{
    if (!mMainHUDWidget)
        mMainHUDWidget = Widget;
}

void ULevelTransitionManager::UpdateTimerWidget()
{
    
    // 종료 시점 넘었을 시, 인덱스가 0 보다 작을 시 코드 중단
    // 주의 : Count 가 인덱스보다 1 많음
    if (mCurrentPhaseIndex >= mProgressionCount - 1
        || mCurrentPhaseIndex < 0)
        return;

    if (!mMainHUDWidget || !IsValid(mMainHUDWidget))
        return;

    FLevelPhaseData CurrentPhase = FLevelPhaseData();
    FLevelPhaseData PrevPhase = FLevelPhaseData();

    FLinearColor    Color;
    
    if (mCurrentPhaseIndex == 0)
    {
        CurrentPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];

        Color *= CurrentPhase.PhaseColorTheme * mPhaseRatio;

        Color.A = 1.0f;
    }
    else if (mCurrentPhaseIndex > 0)
    {
        CurrentPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex];
        PrevPhase = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex - 1];

        Color = PrevPhase.PhaseColorTheme;

        Color.R += (CurrentPhase.PhaseColorTheme.R - PrevPhase.PhaseColorTheme.R) * mPhaseRatio;
        Color.G += (CurrentPhase.PhaseColorTheme.G - PrevPhase.PhaseColorTheme.G) * mPhaseRatio;
        Color.B += (CurrentPhase.PhaseColorTheme.B - PrevPhase.PhaseColorTheme.B) * mPhaseRatio;
        Color.A += (CurrentPhase.PhaseColorTheme.A - PrevPhase.PhaseColorTheme.A) * mPhaseRatio;
    }
    else
        return;

    
        // 프로그레션 바로 전달할 프로그래션 
        // 프로그레션 바의 진행 방향은 1 -> 0  역방향이므로  1에서 차감 시키기
        float Progress = 1.0f - mTotalRatio;
        Progress = FMath::Clamp(Progress, 0.f, 1.0f);

        // UI UPDATE 대상
        // 1. 보이게
        // 2. 총 프로그레션 ( 0 -> 1)
        // 3. 프로그레션 바 색상 ( 현재 페이즈의 프로그레션 기준)
        // 4. 현재 페이즈 타이틀
        mMainHUDWidget->UpdateTransitionTimer(true, Progress, Color, CurrentPhase.PhaseTitle);


        //TODO (승학) 개발 및 디버깅용 UI 출력
#if WITH_EDITOR
        FString PhaseElapsedString;
            if (mCurrentPhaseIndex == 0)
            {
                PhaseElapsedString = FString::Printf(TEXT("%0.1f s / %0.1f s"), mPhaseElapsedTime, CurrentPhase.NextPhaseTriggerTime);
            }
            else if (mCurrentPhaseIndex > 0)
            {
                PhaseElapsedString = FString::Printf(TEXT("%0.1f s / %0.1f s"), mPhaseElapsedTime, (CurrentPhase.NextPhaseTriggerTime - PrevPhase.NextPhaseTriggerTime));
            }

        FString TotalElapsedString = FString::Printf(TEXT("%0.1f s / %0.1f s"), mElapsedTime, mScheduledFullTime);
        mMainHUDWidget->UpdateDevProgressionInfo(mCurrentPhaseIndex, PhaseElapsedString, mPhaseRatio, TotalElapsedString, mTotalRatio);
#endif

}

void ULevelTransitionManager::UpdateSpawnManagerProgressInfo(int32& OutCurrentPhaseIndex, ELevelPhaseType& OutCurrentPhaseType, float& OutElapsedTime, float& OutPhaseElapsedTime, float& OutTotalRatio, float& OutPhaseRatio)
{
    OutCurrentPhaseIndex           = mCurrentPhaseIndex;

    if(mProgressionAsset && 
        mProgressionAsset->PhaseSequence.Num() > 0 && 
        mProgressionAsset->PhaseSequence.IsValidIndex(mCurrentPhaseIndex) )
        OutCurrentPhaseType        = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex].PhaseType;

    OutElapsedTime                    = mElapsedTime;
    OutPhaseElapsedTime            = mPhaseElapsedTime;
    OutTotalRatio                        = mTotalRatio;
    OutPhaseRatio                       = mPhaseRatio;
}

void ULevelTransitionManager::GetElapsedTime(float& OutElapsedTime, float& OutTotalRatio)
{

    OutElapsedTime = mElapsedTime;
    OutTotalRatio = mTotalRatio;
}
