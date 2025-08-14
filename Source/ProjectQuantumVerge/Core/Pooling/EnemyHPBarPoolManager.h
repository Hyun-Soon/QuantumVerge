// Fill out your copyright notice in the Description page of Project Settings.
// Filename: EnemyHPBarPoolManager.h
// Description: HPBar 위젯을 메모리 풀링하여 관리하는 클래스
// Author: 현승학
// Date: 2025-07-08
// Related: FLoatingHPBar.h

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "CombatGameMode.h"
#include "EnemyHPBarPoolManager.generated.h"

class UFLoatingHPBar;
class UGameplayHUD;

UCLASS()
class PROJECTQUANTUMVERGE_API AEnemyHPBarPoolManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyHPBarPoolManager();




    // 풀에서 사용할 UI  클래스
    UPROPERTY(EditAnywhere, Category = "Pool")
    TSubclassOf<UFLoatingHPBar> mHPBarClass;

    // 풀에 저장된 HPBar 목록
    UPROPERTY()
    TArray<UFLoatingHPBar*> mHPBarPool;

    // 풀 크기 지정 = HPBar 
    UPROPERTY(EditAnywhere, Category = "Pool")
    int32                    PoolSize = 20;

    // 최대 풀 크기 지정. 이 값에 다다르면 더이상 풀은 자동 추가되지 않습니다
    UPROPERTY(EditAnywhere, Category = "Pool")
    int32                   mMaxPoolSize = 100;

    // 자동 확장 임계값. 타이머 주기에 현재 풀이 이 값 이상으로 찬게 감지되면 풀을 기본 량의 1배만큼 더 추가합니다
    UPROPERTY(EditAnywhere, Category = "Pool")
    float                    mAutoExpandThresold = 0.8f;

    //주기적인 풀 용량 검사를 수행할 타이머
    FTimerHandle       mPoolUsageMonitorHandle;

    // 타이머 주기 설정
    UPROPERTY(EditAnywhere, Category = "Pool")
    float                       mTimerInterval = 0.3f;

    // 비활성화된 HPBar 를 큐로 관리합니다
	TQueue<int32>       mInactiveHPBarQueue; 

    // 현재 활성 수 카운트 (디버그 빠르게 할 수 있게 해줌)
	int32                        mActiveCount = 0;    




public:
    UGameplayHUD* mHUDWidget = nullptr;
    // 게임플레이컨트롤러의 BeginPlay 로 부터 생성되어있는 GameplayHUD 주소를 전달받아 멤버변수로 기억시킵니다 
    void SetHUDWidget(UGameplayHUD* HUDWidget);

public:
    // 비활성화 중인 HPBar 를  가져와서 쓸 수 있도록 합니다
    UFLoatingHPBar* GetInactiveHPBar();

protected:
    //풀링을 위한 기초 작업을 마무리합니다
    void InitializePool();

    // Called when the game starts or when spawned
    // 여기서 InitializePool 을 호출합니다. 게임 시작 시 원하는 크기의 풀링 만들어줌
    virtual void BeginPlay() override;
    //void Tick(float DeltaSeconds);

    // 풀이 가득찼을 때 추가 해주는 함수 
    // Additional Count 는 BP에서 커스텀 입력된 풀 카운트를 넘겨주면 규칙적으로 확장할 수 있음. 
    // 아니면 정말 필요한 양을 알고있다면 수동입력해도 좋음
    void ExpandPool(int32 AdditionalCount);
    //주기적으로 검사하여 설정한 임계점에 도달하면 자동 확장합니다.
    void CheckUsageAndExpandPool();

public:
    // 어디서든 풀에 접근할 수 있게 해줌
    static AEnemyHPBarPoolManager* GetHPBarPool(UWorld* World)
    {
        auto* GM = Cast<ACombatGameMode>(UGameplayStatics::GetGameMode(World));
        return GM ? GM->GetEnemyHPBarPoolManager() : nullptr;
    }

    // 이 메모리풀과 관련된 디버그 정보 출력합니다
    // 출력할 정보 -> 투사체 Pool 활성화 여부 (모든투사체 다 돌면서)
    void LogPoolStats();

    // 이 HPBar 를 활성화시킴
    void ActivateHPBar(UFLoatingHPBar* HPBar, AActor* TargetActor);

    // 이 HPBar 를 비활성 시킴
    void DeactivateHPBar(UFLoatingHPBar* HPBar);

    // 풀에 있는 모든 HPBar 를 비활성화
    void ForceClearAll();
};
