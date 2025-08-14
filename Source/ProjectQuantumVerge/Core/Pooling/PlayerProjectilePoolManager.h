// Fill out your copyright notice in the Description page of Project Settings.
// Filename: PlayerProjectilePoolManager.h
// Description: 메모리 풀링 기법 :: 플레이어 투사체의 메모리를 미리 풀링합니다. BP로 커스텀화 가능하며, 설정된 값에 기반하여 풀의 점유율을 감시하다가 모자르면 자동으로 증식합니다.
// Author: 현승학
// Date: 2025-07-18
// Related: CombatGameMode.h  ProjectileTest.h

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "CombatGameMode.h"
#include "PlayerProjectilePoolManager.generated.h"

class AProjectileTest;
class UGameplayHUD;
// [Class] APlayerProjectilePoolManager
// Description: 플레이어의 투사체를 미리 생성하여 할당해줍니다. 런타임중 투사체로 인한 GC 요청을 획기적으로 줄일 수 있습니다.
// Usage: 게임모드에서 초기화 되며 싱글턴이 아니더라도 게임모드 동작 방식의 특징 덕분에  한 개만 유지됩니다.  
// GetWorld 가 가능한 시점에이라면 어디에서든 추가적인 참조 없이 APlayerProjectilePoolManager::GetProjectilePool()  로 이 풀을 가져올 수 있습니다 (스태틱함수)
UCLASS()
class PROJECTQUANTUMVERGE_API APlayerProjectilePoolManager : public AActor
{
	GENERATED_BODY()
	
public:
    APlayerProjectilePoolManager();


    // 풀에서 사용할 투사체 클래스
    UPROPERTY(EditAnywhere, Category = "Pool")
    TSubclassOf<AProjectileTest> mProjectileClass;

    // 풀에 저장된 투사체 목록
    UPROPERTY()
    TArray<AProjectileTest*> mProjectilePool;

    // 풀 크기 지정 = 투사체 1000개로 먼저 테스트. 1000개 쉽게 도달하는지 볼 것임.
    UPROPERTY(EditAnywhere, Category = "Pool")
    int32                    PoolSize = 50;

    // 최대 풀 크기 지정. 이 값에 다다르면 더이상 풀은 자동 추가되지 않습니다
    UPROPERTY(EditAnywhere, Category = "Pool")
    int32                   mMaxPoolSize = 500;

    // 자동 확장 임계값. 타이머 주기에 현재 풀이 이 값 이상으로 찬게 감지되면 풀을 기본 량의 1배만큼 더 추가합니다
    UPROPERTY(EditAnywhere, Category = "Pool")
    float                    mAutoExpandThresold=0.8f;

    //주기적인 풀 용량 검사를 수행할 타이머
    FTimerHandle       mPoolUsageMonitorHandle;
    // 타이머 주기 설정
    UPROPERTY(EditAnywhere, Category = "Pool")
    float                       mTimerInterval=0.3f;

public:
    UGameplayHUD* mHUDWidget = nullptr;
    // 게임플레이컨트롤러의 BeginPlay 로 부터 생성되어있는 GameplayHUD 주소를 전달받아 멤버변수로 기억시킵니다 
    void SetHUDWidget(UGameplayHUD* HUDWidget);


public:
    // 비활성화 중인 투사체를 가져와서 쓸 수 있도록 합니다
    AProjectileTest* GetInactiveProjectile();
        
protected:
    //풀링을 위한 기초 작업을 마무리합니다
    void InitializePool();

protected:
	// Called when the game starts or when spawned
    // 여기서 InitializePool 을 호출합니다. 게임 시작 시 원하는 크기의 풀링 만들어줌
	virtual void BeginPlay() override;
    //void Tick(float DeltaSeconds);

protected:
    // 풀이 가득찼을 때 추가 해주는 함수 
    // Additional Count 는 BP에서 커스텀 입력된 풀 카운트를 넘겨주면 규칙적으로 확장할 수 있음. 
    // 아니면 정말 필요한 양을 알고있다면 수동입력해도 좋음
    void ExpandPool(int32 AdditionalCount);
    //주기적으로 검사하여 설정한 임계점에 도달하면 자동 확장합니다.
    void CheckUsageAndExpandPool();

public:
    // 어디서든 풀에 접근할 수 있게 해줌
    static APlayerProjectilePoolManager* GetProjectilePool(UWorld* World)
    {
        auto* GM = Cast<ACombatGameMode>(UGameplayStatics::GetGameMode(World));
        return GM ? GM->GetProjectilePoolManager() : nullptr;
    }

public:
    // 이 메모리풀과 관련된 디버그 정보 출력합니다
    // 출력할 정보 -> 투사체 Pool 활성화 여부 (모든투사체 다 돌면서)
    void LogPoolStats();
};
