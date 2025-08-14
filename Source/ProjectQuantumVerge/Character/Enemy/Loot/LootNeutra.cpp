// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Enemy/Loot/LootNeutra.h"
#include  "Pooling/LootNeutraPoolManager.h"
#include "GameplayEffectNeutraPickedup.h"

ALootNeutra::ALootNeutra()
{

	// 루팅 베이스 값 초기화
	mLootValue = 50;
	mMagnitude = 1.0f;

	//GameplayEffect Setup
	mDataEffectClass = UGameplayEffectNeutraPickedup::StaticClass();
	mSetByCallerTagName = FName("Data.NeutraValue");

	//Mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Script/Engine.StaticMesh'/Game/Meshes/Loot/Neutra01/acf210402d821c3816410a903ced55ea.acf210402d821c3816410a903ced55ea'"));
	if (CubeMesh.Succeeded())
		mMesh->SetStaticMesh(CubeMesh.Object);
	mMesh->SetWorldScale3D(FVector(0.8f));

	//static ConstructorHelpers::FObjectFinder<UMaterialInterface> LootMat(TEXT("/Script/Engine.Material'/Game/Meshes/Loot/Neutra01/Material_002.Material_002'"));
	//if (LootMat.Succeeded())
	//	mMesh->SetMaterial(0, LootMat.Object);

	/*mNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	mNiagaraComponent->SetupAttachment(RootComponent);
	mNiagaraComponent->SetAutoActivate(true);
	
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem>	DropVFX(TEXT("/Script/Niagara.NiagaraSystem'/Game/DrapEffet/VFX/NE_drop_effects06.NE_drop_effects06'"));
	if (DropVFX.Succeeded())
	{
		mNiagaraComponent->SetAsset(DropVFX.Object);
	}
	mNiagaraComponent->SetWorldScale3D(FVector(2.0f));*/

	//DetectionSphere 재정의
	mDetectionSphere->SetSphereRadius(500);

	//PickupSphere 재정의
	mPickupSphere->SetVisibility(true);
	mPickupSphere->SetSphereRadius(mMesh->Bounds.BoxExtent.X + 50);

	// 생명주기 재정의
	// SetLifeSpan(15.0f);

}

void ALootNeutra::Init(FVector TargetLocation, float NewValue)
{
	// 값 설정
	mLootValue = NewValue;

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
	if (NewValue >= 500.0f)
	{
		mLifeTime = 300.0f;
	}

	else if (NewValue >= 200.0f)
	{
		mLifeTime = 30.0f;
	}

	else
	{
		mLifeTime = 15.0f;
	}

	// 위치 변경
	SetActorLocation(TargetLocation);

	// Tick 다시 활성화
	SetActorTickEnabled(true);

}

void ALootNeutra::Deactivate()
{
	mMesh->SetVisibility(false);

	mDetectionSphere->SetCollisionProfileName(TEXT("IgnoreComponent"));
	mDetectionSphere->SetVisibility(false);
	mPickupSphere->SetCollisionProfileName(TEXT("IgnoreComponent"));
	mPickupSphere->SetVisibility(false);

	// 클래스 초기값 복원
	mMovementState = ELootMovementState::Stop;

	mLootValue = 50;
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
		ALootNeutraPoolManager::GetPool(GetWorld())->DeactivateElement(this);
		bIsActive = false;
	}
}