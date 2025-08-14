// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Pooling/LootNeutraPoolManager.h"
#include "Loot/LootNeutra.h"
#include "UI/HUD/GameplayHUD.h"
#include "WidgetManager.h"

// Sets default values
ALootNeutraPoolManager::ALootNeutraPoolManager()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ALootNeutraPoolManager::BeginPlay()
{
    Super::BeginPlay();

    // 풀 초기화 = 할당 
    InitializePool();

    GetWorldTimerManager().SetTimer(mPoolUsageMonitorHandle, this, &ALootNeutraPoolManager::CheckUsageAndExpandPool, mTimerInterval, true);
}

void ALootNeutraPoolManager::SetHUDWidget(UGameplayHUD* HUDWidget)
{
    if (!HUDWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("FCTPoolManager :: SetHUDWidget :: HUDWidget is nullptr"));
        return;
    }

    mHUDWidget = HUDWidget;
}

// 풀 초기화 (풀 인스턴스 최초 생성 시 호출)
void ALootNeutraPoolManager::InitializePool()
{
    // 반드시 BP 로 설정한 클래스가 있어야 함. 런타임에서 멤버 변수 조절이 쉬운 BP 로 통제하기 위해 코드를 짰습니다. (클래스 주소 미리 받아두는 코드가 여기엔 없음)
    if (!mTargetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("ALootNeutraPoolManager :: Pool Class is not set in PoolManager."));
        return;
    }

    for (int32 i = 0; i < PoolSize; ++i)
    {
        ALootNeutra* LootActor = GetWorld()->SpawnActor<ALootNeutra>(mTargetClass, FVector::ZeroVector, FRotator::ZeroRotator);

        if (LootActor)
        {
            // 비활성화 상태로 초기화
            LootActor->Deactivate();
            // 풀에 기억시킴
            mPool.Add(LootActor);
            // 큐에 이 인덱스를 기록함 
            mInactivePoolQueue.Enqueue(i);
        }
    }

}

//풀 확장 함수
void ALootNeutraPoolManager::ExpandPool(int32 AdditionalCount)
{
    // 블루프린트에 지정하지 않은 경우 확장 불가 -> 이 클래스는 블루프린트를 반드시 생성하고 Gamemode 에서 해당 BP 를 할당해야 합니다(클래스를 직접하면 작동안함)
    if (!mTargetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("ALootNeutraPoolManager :: ExpandPool Failure :: Class is not set ! "));
        return;
    }

    // 현재 풀 크기가 이미 허용량에 도달했으면 추가 하지 않음
    if (mPool.Num() >= mMaxPoolSize)
    {
        UE_LOG(LogTemp, Warning, TEXT("ALootNeutraPoolManager :: Expanding terminated ! :: Pool Size Reached to limit!"));
        return;
    }

    // 추가한다고 전달받은 양이 한계보다 높은 경우 한계까지로만 제한합니다
    int32 ActualAddCount = FMath::Min(AdditionalCount, mMaxPoolSize - mPool.Num());

    // 큐가 병행되는 방식이기 때문에 큐에 추가할 인덱스 시작점을 미리 받아둠
    int32 StartIndex = mPool.Num();
    for (int32 i = 0; i < ActualAddCount; ++i)
    {
        // 메모리 풀 한 유닛 생성  
        ALootNeutra* LootActor = GetWorld()->SpawnActor<ALootNeutra>(mTargetClass, FVector::ZeroVector, FRotator::ZeroRotator);
        if (LootActor)
        {
            LootActor->Deactivate();
            // 풀에 기억시킴
            mPool.Add(LootActor);
            // 큐에 이 인덱스를 기록함 
            mInactivePoolQueue.Enqueue(StartIndex + i);
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("ALootNeutraPoolManager :: MemoryPool Extended :: Number ++ %d / Current Pool Size ++ %d"), ActualAddCount, mPool.Num());
}

void ALootNeutraPoolManager::CheckUsageAndExpandPool()
{
    if (mPool.Num() == 0)
        return;

    float UsageRate = static_cast<float>(mActiveCount) / static_cast<float>(mPool.Num());

    if (UsageRate >= mAutoExpandThresold)
    {
        ExpandPool(PoolSize);
    }

    LogPoolStats();

}


// 현재 풀의 가용량을 로그로 출력해줍니다
void ALootNeutraPoolManager::LogPoolStats()
{
#if WITH_EDITOR
    int32 CurrentSize = mPool.Num();
    int32 InactiveCount = CurrentSize - mActiveCount;

    //UE_LOG(LogTemp, Log, TEXT("AFloatingCombatTextPoolManager ::  Active: %d / Inactive: %d"), mActiveCount, InactiveCount);

    float UsageRate = static_cast<float>(mActiveCount) / static_cast<float>(CurrentSize) * 100.0f;
    FString OutputString = FString::Printf(TEXT("%03d | %03d | %0.1f%%"), mActiveCount, InactiveCount, UsageRate);
    mHUDWidget->UpdateDevPoolingLootNeutra(OutputString);
#endif
}

ALootNeutra* ALootNeutraPoolManager::GetInactiveLoot()
{

    // 확장 후 첫 번째 추가된 것 반환
    int32 Index;
    if (mInactivePoolQueue.Dequeue(Index))
    {
        return mPool.IsValidIndex(Index) ? mPool[Index] : NULL;
    }

    // 캐시에 없으면 선형탐색으로 fallback 하기  -> 여기 오면 비정상이긴 함...
    for (ALootNeutra* Pair : mPool)
    {
        if (Pair && !Pair->bIsActive)
        {
            return Pair;
        }
    }

    // 여기 까지 왔다면 풀에 비활성화 FCT 가 없는 것.. 으아아아앙
    return nullptr;

}

void ALootNeutraPoolManager::ActivateElement(ALootNeutra* Element, FVector TargetLocation, float NewValue)
{
    Element->Init(TargetLocation, NewValue);

    ++mActiveCount;
}

void ALootNeutraPoolManager::DeactivateElement(ALootNeutra* Element)
{
    int32 Index = mPool.Find(Element);
    if (Index != INDEX_NONE)
    {
        mInactivePoolQueue.Enqueue(Index);
        --mActiveCount;
    }
}

// 모든 데이터를 한번에 제거 하기 위한 용도
// 아직 코드 안짬
void ALootNeutraPoolManager::ForceClearAll()
{

}

