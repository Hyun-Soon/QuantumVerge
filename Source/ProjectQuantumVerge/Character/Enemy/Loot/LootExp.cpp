// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Enemy/Loot/LootExp.h"
#include "GameplayEffectExpPickup.h"
#include "Pooling/LootExpPoolManager.h"

ALootExp::ALootExp()
{
	//GameplayEffect Setup
	mDataEffectClass = UGameplayEffectExpPickup::StaticClass();
	mSetByCallerTagName = FName("Data.ExpValue");

	//Mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (CubeMesh.Succeeded())
		mMesh->SetStaticMesh(CubeMesh.Object);
	mMesh->SetWorldScale3D(FVector(0.35f));
	mMesh->SetRelativeRotation(FRotator(-45.0f, 0.0f, 43.0f));

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> LootMat(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/MTLootBase_Inst.MTLootBase_Inst'"));
	if (LootMat.Succeeded())
	{
		mMesh->SetMaterial(0, LootMat.Object);
		UMaterialInstanceDynamic* DynMat = mMesh->CreateDynamicMaterialInstance(0);

		if (DynMat)
			mDynamicMtrl = DynMat;
	}


	
	//DetectionSphere 재정의
	mDetectionSphere->SetSphereRadius(500);

	//PickupSphere 재정의
	mPickupSphere->SetVisibility(true);
	mPickupSphere->SetSphereRadius(mMesh->Bounds.BoxExtent.X + 50);

	// 생명주기 재정의  -->  풀링 방식으로 바꾸어서 해제
	//SetLifeSpan(30.0f);

	mNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	mNiagaraComponent->SetupAttachment(RootComponent);
	mNiagaraComponent->SetAutoActivate(true);
}



void ALootExp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float CurrentYaw = mMesh->GetRelativeRotation().Yaw;
	float TargetYaw = bYawIncreasing ? 63.0f : 23.0f; // 기준 43 ± 20
	float NewYaw = FMath::FInterpTo(CurrentYaw, TargetYaw, DeltaTime, 2.0f);

	FRotator NewRot = mMesh->GetRelativeRotation();
	NewRot.Yaw = NewYaw;
	mMesh->SetRelativeRotation(NewRot);

	// 방향 전환 조건
	if (FMath::Abs(NewYaw - TargetYaw) < 1.0f)
	{
		bYawIncreasing = !bYawIncreasing;
	}
}

void ALootExp::Init(FVector TargetLocation, float ExpValue, FLinearColor Color)
{
	// 경험치 값 설정
	mLootValue = ExpValue;
	
	// 경험치수준에 따른 색상 설정
	if (mDynamicMtrl)
	{
		mDynamicMtrl->SetVectorParameterValue(FName("EmissiveColor"), Color);
	}

	// 활성화 분기가 필요하다면 추가 플래그
	bIsActive = true;

	// 충돌 설정 복원
	mMesh->SetVisibility(true);

	mDetectionSphere->SetCollisionProfileName(TEXT("Loot"));
	mDetectionSphere->SetVisibility(true);
	mPickupSphere->SetCollisionProfileName(TEXT("Loot"));
	mPickupSphere->SetVisibility(true);

	// 시간 초기화
	mMovementAlpha = 0.0f;
	mElapsedTime = 0.0f;

	// Exp 값 크기에 따른 자동 제거 시간 차등 설정
	if (ExpValue >= 1000.0f)
	{
		mLifeTime = 300.0f;
	}

	else if (ExpValue >= 500.0f)
	{
		mLifeTime = 30.0f;
	}

	else
	{
		mLifeTime = 20.0f;
	}
	
	// 위치 변경
	SetActorLocation(TargetLocation);

	// Tick 다시 활성화
	SetActorTickEnabled(true);

}

void ALootExp::Deactivate()
{
	mMesh->SetVisibility(false);

	mDetectionSphere->SetCollisionProfileName(TEXT("IgnoreComponent"));
	mDetectionSphere->SetVisibility(false);
	mPickupSphere->SetCollisionProfileName(TEXT("IgnoreComponent"));
	mPickupSphere->SetVisibility(false);

	// 클래스 초기값 복원
	mMovementState = ELootMovementState::Stop;

	mLootValue = 350;
	mMagnitude = 1.0f;

	bIsAttracting = false;

	mMovementAlpha = 0.0f;
	mTotalTime = 1.0f;

	mElapsedTime = 0.0f;

	// 위치 이동 (안보이는 아래로)
	SetActorLocation(FVector(0, 0, -99999));

	// Tick 해제
	SetActorTickEnabled(false);

	// 사용하다가 호출된 경우 반환 처리
	if (bIsActive)
	{
		ALootExpPoolManager::GetPool(GetWorld())->DeactivateElement(this);
		bIsActive = false;
	}
}