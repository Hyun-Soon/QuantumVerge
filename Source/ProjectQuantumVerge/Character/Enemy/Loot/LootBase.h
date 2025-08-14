// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "LootBase.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API ALootBase : public AActor
{
	GENERATED_BODY()
	
public:	
	ALootBase();

	enum class ELootMovementState : uint8
	{
		Stop,
		Repel,
		Attract
	};

protected:
	virtual void BeginPlay() override;

protected:
	// TODO(승학) 
	// Tick 대체하여 연산 줄여보기 
	FTimerHandle		mReplaceTickTimer;
	float						mElapsedTime = 0;
	float						mCustomTickInterval = 0.0333f;

	virtual void ReplaceTick(float DeltaTime);

public:	
	virtual void Tick(float DeltaTime) override;

protected:
	UFUNCTION()
	void OnFirstOverlapBegin(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex,
		bool bFromSweep, 
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnSecondOverlapBegin(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

protected:
	// [Var] mDetectionSphere
	// Description: 플레이어를 처음 감지하여 이동을 시작하게 하는 콜라이더(크기 큼)
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> mDetectionSphere;

	// [Var] mPickupSphere
	// Description: 플레이어가 충분히 가까워졌는지 판단하는 콜라이더(크기 작음)
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> mPickupSphere;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> mMesh;

	// [Var] mLootValue
	// Description: Loot가 제공하는 획득량( 경험치 , 재화 등)
	//float mLootValue=350;

	float mLootValue = 350;

	// TODO(승학)  현순님 --> 
	//  확장성을 고려해 배율 지표도 추가합니다 (경험치 * 배율) 로 넘깁니다
	// [Var] mMagnitude
	// Description: 자신의 경험치에 특정 배율을 곱해줍니다 
	float mMagnitude = 1.0f;

	//플레이어로부터 멀어졌다가 다시 돌아올 때, 다시 Overlap 감지 방지하는 변수
	bool bIsAttracting = false;

	class APlayerCharacter* mTarget = nullptr;

	// [Var] mMoveSpeed
	// Description: Loot 이동 속도
	float mMoveSpeed = 1.0f;

	// [Var] mMovementState
	// Description: Loot 움직임 상태
	ELootMovementState mMovementState = ELootMovementState::Stop;

	// [Var] mRepelDestLocation
	// Description: 플레이어로부터 멀어질 때의 목적지
	FVector mRepelDestLocation;

	// [Var] mMovementAlpha
	// Description: Repel, Attract 진행 누적 시간. 0 ~ 1 사이의 값을 가짐.
	float mMovementAlpha = 0.0f;

	// [Var] mTotalTime
	// Description: 플레이어로부터 멀어지고, 가까워지는 데 걸리는 시간
	float mTotalTime = 1.0f;

	//승학
	// [Var] mDataEffectClass;
	// Description: Data. 접두어로 전달할 가변 이펙트  (XP / Neutra / XXX 등) 
	// 자손에서 재정의해서 각 이펙트로 전달하면 됩니다! 
	UPROPERTY(EditDefaultsOnly, Category = "Loot|GameplayEffect");
	TSubclassOf<UGameplayEffect>			mDataEffectClass;

	// [Var] mSetByCallerTagName;
	// Description: Data. 접두어로 전달할 가변 이펙트  (XP / Neutra / XXX 등) 
	// 자손에서 재정의해서 각 이펙트로 전달하면 됩니다! 
	UPROPERTY(EditDefaultsOnly, Category = "Loot|GameplayEffect");
	FName												mSetByCallerTagName = FName("Data.ExpValue");

	// 자동 Deactivate 까지 소요되는 시간;
	float			mLifeTime = 15.0f;
	// 월드에 사용가능하게 등장 후 경과된 시간
	// (풀인 경우 대여 이후 시간)

public:
	bool			bIsActive = false;

public:
	virtual void Deactivate();
};
