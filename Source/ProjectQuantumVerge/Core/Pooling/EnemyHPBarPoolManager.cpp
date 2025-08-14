// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Pooling/EnemyHPBarPoolManager.h"
#include "UI/HUD/FLoatingHPBar.h"   
#include "WidgetManager.h"
#include "UI/HUD/GameplayHUD.h"

// Sets default values
AEnemyHPBarPoolManager::AEnemyHPBarPoolManager()
{
    PrimaryActorTick.bCanEverTick = false;

}

void AEnemyHPBarPoolManager::BeginPlay()
{
    Super::BeginPlay();
    InitializePool();

    GetWorldTimerManager().SetTimer(mPoolUsageMonitorHandle, this, &AEnemyHPBarPoolManager::CheckUsageAndExpandPool, mTimerInterval, true);
}

//void APlayerProjectilePoolManager::Tick(float DeltaSeconds)
//{
//    Super::Tick(DeltaSeconds);
//
//
//}


//풀 확장 함수
void AEnemyHPBarPoolManager::ExpandPool(int32 AdditionalCount)
{
    // 블루프린트에 지정하지 않은 경우 확장 불가 -> 이 클래스는 블루프린트를 반드시 생성하고 Gamemode 에서 해당 BP 를 할당해야 합니다(클래스를 직접하면 작동안함)
    if (!mHPBarClass)
    {
        UE_LOG(LogTemp, Error, TEXT("APlayerProjectilePoolManager :: ExpandPool Failure :: ProjectileClass is not set ! "));
        return;
    }

    // 현재 풀 크기가 이미 허용량에 도달했으면 추가 하지 않음
    if (mHPBarPool.Num() >= mMaxPoolSize)
    {
        UE_LOG(LogTemp, Warning, TEXT("AEnemyHPBarPoolManager :: Expanding terminated ! :: Pool Size Reached to limit!"));
        return;
    }

    // 추가한다고 전달받은 양이 한계보다 높은 경우 한계까지로만 제한합니다
    int32 ActualAddCount = FMath::Min(AdditionalCount, mMaxPoolSize - mHPBarPool.Num());

    // 큐가 병행되는 방식이기 때문에 큐에 추가할 인덱스 시작점을 미리 받아둠
    int32 StartIndex = mHPBarPool.Num();
    for (int32 i = 0; i < ActualAddCount; ++i)
    {
        // 메모리 풀 한 유닛 생성  
        UFLoatingHPBar* NewHPBar = CreateWidget<UFLoatingHPBar>(GetWorld(), mHPBarClass);
        if (NewHPBar)
        {
            NewHPBar->SetVisibility(ESlateVisibility::Collapsed);
            NewHPBar->SetIsEnabled(false);
            NewHPBar->InvalidateLayoutAndVolatility();
            NewHPBar->AddToViewport(4);
            NewHPBar->SetAlignmentInViewport(FVector2D(0.5f, 0.5f));
            // 풀에 기억시킴
            mHPBarPool.Add(NewHPBar);
            // 큐에 이 인덱스를 기록함 
            mInactiveHPBarQueue.Enqueue(StartIndex + i); 
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("AEnemyHPBarPoolManager :: MemoryPool Extended :: Number ++ %d / Current Pool Size ++ %d"), ActualAddCount, mHPBarPool.Num());
}


// 주기적으로 호출하여(타이머에 의해) 풀을 확장해야 하는지 판단하고 자동으로 확장시킵니다. 
// 또한 현재 가용량을 로그로 보여줍니다
void AEnemyHPBarPoolManager::CheckUsageAndExpandPool()
{
    if (mHPBarPool.Num() == 0)
        return;

    float UsageRate = static_cast<float>(mActiveCount) / static_cast<float>(mHPBarPool.Num());

    if (UsageRate >= mAutoExpandThresold)
    {
        ExpandPool(PoolSize);
    }

    LogPoolStats();

}

// 풀 초기화 (풀 인스턴스 최초 생성 시 호출)
void AEnemyHPBarPoolManager::InitializePool()
{
    // 반드시 BP 로 설정한 클래스가 있어야 함. 런타임에서 멤버 변수 조절이 쉬운 BP 로 통제하기 위해 코드를 짰습니다. (클래스 주소 미리 받아두는 코드가 여기엔 없음)
    if (!mHPBarClass)
    {
        UE_LOG(LogTemp, Error, TEXT("ProjectileClass is not set in PoolManager."));
        return;
    }

    for (int32 i = 0; i < PoolSize; ++i)
    {
        UFLoatingHPBar* NewHPBar = CreateWidget<UFLoatingHPBar>(GetWorld(), mHPBarClass);
       
        NewHPBar->SetIsEnabled(false);
        NewHPBar->SetVisibility(ESlateVisibility::Collapsed);
        NewHPBar->InvalidateLayoutAndVolatility();
        NewHPBar->AddToViewport(4);
        NewHPBar->SetAlignmentInViewport(FVector2D(0.5f, 0.5f));
        // 비활성화 함수 만들어야 함
        // NewHPBar->DeactivateProjectile(); // 모든 투사체 비활성화로 초기화 하기
        mHPBarPool.Add(NewHPBar);

        //비활성화 목록(번호) 넣어두기 -> 빠른 캐싱
        mInactiveHPBarQueue.Enqueue(i);
    }
   
}

// 게임플레이 HUD 위젯의 주소를 설정합니다. 
// 현재 코드에서는 이 위젯을 게임플레이 컨트롤러에서 비긴플레이 시 생성합니다
// 그리고 바로 이곳으로 전달하기 때문에 자동적으로 할당받게 됩니다. 
// (이 클래스는 게임모드에의해 그 시점에 이미 생성되어있고 전달받을 준비가 되어있어 해당 BP버전의 BPGameplayGamemode 를 쓰기만 한다면 성공해야 정상입니다)
void AEnemyHPBarPoolManager::SetHUDWidget(UGameplayHUD* HUDWidget)
{
    if (!HUDWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("HPBarPoolManager :: SetHUDWidget :: HUDWidget is nullptr"));
        return;
    }

    mHUDWidget = HUDWidget;
}

// 큐에접근하여 비활성화 중인 HPBar 를 반환받습니다 반환에 성공하면 큐에서는 제거됩니다.
// 정말 있어서는 안되지만 캐시에 없는경우 풀의 리스트를 선형탐색하여 반환할겁니다. 
// 근데 여기서는 큐를 관리하는 코드가 많이 꼬였다는 의미의므로 ... 저기까지 가면 디버깅해야 한단 소리입죠.. ㅋㅋ
UFLoatingHPBar* AEnemyHPBarPoolManager::GetInactiveHPBar()
{

    // 확장 후 첫 번째 추가된 것 반환
    int32 Index;
    if (mInactiveHPBarQueue.Dequeue(Index))
    {
		return mHPBarPool.IsValidIndex(Index) ? mHPBarPool[Index] : NULL;   
    }

    // 캐시에 없으면 선형탐색으로 fallback 하기  -> 여기 오면 비정상이긴 함...
    for (UFLoatingHPBar* HPBar : mHPBarPool)
    {
        if (HPBar && !HPBar->bIsActive)
        {
            return HPBar;
        }
    }

    // 여기 까지 왔다면 풀에 비활성화 HPBar 가 없는 것.. 으아아아앙
    return nullptr; 

}

// 현재 풀의 가용량을 로그로 출력해줍니다
void AEnemyHPBarPoolManager::LogPoolStats()
{
#if WITH_EDITOR
    int32 CurrentSize = mHPBarPool.Num();
    int32 InactiveCount = CurrentSize - mActiveCount;

    //UE_LOG(LogTemp, Log, TEXT("Enemy HPBar  Pool  - Active: %d / Inactive: %d"), mActiveCount, InactiveCount);

    float UsageRate = static_cast<float>(mActiveCount) / static_cast<float>(CurrentSize) * 100.0f;
    FString OutputString = FString::Printf(TEXT("%03d | %03d | %0.1f%%"), mActiveCount, InactiveCount, UsageRate );
    mHUDWidget->UpdateDevPoolingHPBar(OutputString);
#endif
}

// HPBar 를 활성화시킵니다  
// 보통 GetInactiveHPBar() 를 통해 받아온 HPBar 를 이곳으로 다시 전달해서 처리할겁니다
// HP 바를 HUD 의 차일드로 추가하고 , 위젯을 사용가능하게 초기화합니다
void AEnemyHPBarPoolManager::ActivateHPBar(UFLoatingHPBar* HPBar, AActor* TargetActor)
{
    if (HPBar->GetParent() != nullptr)
    {
        HPBar->RemoveFromParent();
    }

    HPBar->InitHPBar(TargetActor);


     ++mActiveCount;
}

// 활성 중인 HP 바를 비활성화 처리합니다
// 원본 풀 데이터배열에서 해당 인덱스를 찾아서 큐에 다시 돌려놓습니다
void AEnemyHPBarPoolManager::DeactivateHPBar(UFLoatingHPBar* HPBar)
{
    //HPBar->SetVisibility(ESlateVisibility::Collapsed);
    //HPBar->RemoveFromParent();
    //HPBar->bIsActive = false;

    int32 Index = mHPBarPool.Find(HPBar);
    if (Index != INDEX_NONE)
    {
        mInactiveHPBarQueue.Enqueue(Index);

        --mActiveCount;
    }
    
}

// 모든 데이터를 한번에 제거 하기 위한 용도
// 아직 코드 안짬
void AEnemyHPBarPoolManager::ForceClearAll()
{

}