// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Pooling/PlayerProjectilePoolManager.h"
#include "Skill/ActorBased/ProjectileTest.h"
#include "HUD/GameplayHUD.h"

// Sets default values
APlayerProjectilePoolManager::APlayerProjectilePoolManager()
{
    PrimaryActorTick.bCanEverTick = false;
    
}

void APlayerProjectilePoolManager::BeginPlay()
{
    Super::BeginPlay();
    InitializePool();

    GetWorldTimerManager().SetTimer(mPoolUsageMonitorHandle, this, &APlayerProjectilePoolManager::CheckUsageAndExpandPool, mTimerInterval, true);
}

//void APlayerProjectilePoolManager::Tick(float DeltaSeconds)
//{
//    Super::Tick(DeltaSeconds);
//
//
//}


void APlayerProjectilePoolManager::ExpandPool(int32 AdditionalCount)
{
    if (!mProjectileClass)
    {
        UE_LOG(LogTemp, Error, TEXT("APlayerProjectilePoolManager :: ExpandPool Failure :: ProjectileClass is not set ! "));
        return;
    }

    if (mProjectilePool.Num() >= mMaxPoolSize)
        return;

    for (int32 i = 0; i < AdditionalCount; ++i)
    {
        AProjectileTest* NewProjectile = GetWorld()->SpawnActor<AProjectileTest>(mProjectileClass, FVector::ZeroVector, FRotator::ZeroRotator);

        if (NewProjectile)
        {
            NewProjectile->DeactivateProjectile();
            mProjectilePool.Add(NewProjectile);
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("PlayerProjectilePoolManager :: MemoryPool Extended :: Number ++ %d / Current Pool Size ++ %d"), AdditionalCount, mProjectilePool.Num());
}

void APlayerProjectilePoolManager::CheckUsageAndExpandPool()
{
    int32 ActiveCount = 0;
    for (AProjectileTest* Projectile : mProjectilePool)
    {
        if (Projectile && Projectile->bIsActive)
            ++ActiveCount;
    }

    float UsageRate = (float)ActiveCount / (float)mProjectilePool.Num();

    if (UsageRate >= mAutoExpandThresold)
    {
        ExpandPool(PoolSize);
    }

    LogPoolStats();
}

void APlayerProjectilePoolManager::InitializePool()
{
    if (!mProjectileClass)
    {
        UE_LOG(LogTemp, Error, TEXT("ProjectileClass is not set in PoolManager."));
        return;
    }

    for (int32 i = 0; i < PoolSize; ++i)
    {
        AProjectileTest* NewProjectile = GetWorld()->SpawnActor<AProjectileTest>(mProjectileClass, FVector::ZeroVector, FRotator::ZeroRotator);
        NewProjectile->DeactivateProjectile(); // 모든 투사체 비활성화로 초기화 하기
        mProjectilePool.Add(NewProjectile);
    }
}

void APlayerProjectilePoolManager::SetHUDWidget(UGameplayHUD* HUDWidget)
{
    if (!HUDWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("FCTPoolManager :: SetHUDWidget :: HUDWidget is nullptr"));
        return;
    }

    mHUDWidget = HUDWidget;
}


AProjectileTest* APlayerProjectilePoolManager::GetInactiveProjectile()
{

    // 확장 후 첫 번째 추가된 것 반환
    for (AProjectileTest* Projectile : mProjectilePool)
    {
        if (Projectile && !Projectile->bIsActive)
        {
            return Projectile;
        }
    }

    return nullptr; // 최종적으로도 없으면 안전 리턴

}

void APlayerProjectilePoolManager::LogPoolStats()
{
#if WITH_EDITOR
    int32 Active = 0, Inactive = 0;

    for (AProjectileTest* Projectile : mProjectilePool)
    {
        if (Projectile && Projectile->bIsActive)
            ++Active;
        else
            ++Inactive;
    }

    //UE_LOG(LogTemp, Log, TEXT("ProjectileTest Pool  - Active: %d / Inactive: %d"), Active, Inactive);
    int32 CurrentSize = mProjectilePool.Num();

    float UsageRate = static_cast<float>(Active) / static_cast<float>(CurrentSize) * 100.0f;
    FString OutputString = FString::Printf(TEXT("%03d | %03d | %0.1f%%"), Active, Inactive, UsageRate);

    mHUDWidget->UpdateDevPoolingProjectile(OutputString);
#endif
}
