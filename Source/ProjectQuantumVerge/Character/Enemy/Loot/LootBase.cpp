// Fill out your copyright notice in the Description page of Project Settings.


#include "LootBase.h"
#include "PlayerCharacter.h"
#include "Effects/Experience/GameplayEffectExpPickup.h"

ALootBase::ALootBase()
{
	PrimaryActorTick.bCanEverTick = true;

	//Mesh
	mMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	//static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	//if (CubeMesh.Succeeded())
	//	mMesh->SetStaticMesh(CubeMesh.Object);
	mMesh->SetWorldScale3D(FVector(0.5f));

	//static ConstructorHelpers::FObjectFinder<UMaterialInstance> LootMat(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/MTLootBase_Inst.MTLootBase_Inst'"));
	//if (LootMat.Succeeded())
	//	mMesh->SetMaterial(0, LootMat.Object);
	SetRootComponent(mMesh);
	mMesh->SetCollisionProfileName(TEXT("IgnoreComponent"));

	//TODO(승학) 룻EXp , 룻기타재화 등 자손들이 클래스 유연하게 쓰도록 멤버로 바꾸었습니다
	// 따라서 멤버는 초기화 해줘야합니다. BP 로 만드는 경우 에디터에서 가능하고 기본값으로 EXP 를 할당하겠습니다.
	mDataEffectClass = UGameplayEffectExpPickup::StaticClass();

	//DetectionSphere
	mDetectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("OuterSphere"));
	mDetectionSphere->SetupAttachment(mMesh);
	mDetectionSphere->SetVisibility(true);
	mDetectionSphere->SetCollisionProfileName(TEXT("Loot"));
	//TODO(현순) :: MagicNumber
	mDetectionSphere->SetSphereRadius(500.0f);

	//PickupSphere
	mPickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InnerSphere"));
	mPickupSphere->SetupAttachment(mMesh);
	mPickupSphere->SetVisibility(true);
	mPickupSphere->SetCollisionProfileName(TEXT("Loot"));
	//TODO(현순) :: MagicNumber
	mPickupSphere->SetSphereRadius(mMesh->Bounds.BoxExtent.X + 50);

	// SetLifeSpan(15.0f);

	mDetectionSphere->OnComponentBeginOverlap.AddDynamic(this, &ALootBase::OnFirstOverlapBegin);
	mPickupSphere->OnComponentBeginOverlap.AddDynamic(this, &ALootBase::OnSecondOverlapBegin);
}

void ALootBase::BeginPlay()
{
	Super::BeginPlay();

	//Tick 대체하기 (성능 최적화)

}

void ALootBase::ReplaceTick(float DeltaTime)
{
	//Debug
	if (CVarDebugLines.GetValueOnGameThread() == 1)
	{
		//DebugLine 대체
		DrawDebugSphere(
			GetWorld(),
			mDetectionSphere->GetComponentLocation(),
			mDetectionSphere->GetScaledSphereRadius(),
			10,
			FColor::Red,
			false,
			0.05f,
			0,
			1.5f
		);
	}

	if (!bIsAttracting)
		return;

	const FVector TargetLocation = mTarget->GetActorLocation();
	const FVector CurrentLocation = GetActorLocation();

	mMovementAlpha += DeltaTime;

	float Alpha = FMath::Clamp(mMovementAlpha / mTotalTime, 0.0f, 1.0f);
	FVector NewLocation;

	//끌어당겨지고 있는 경우
	if (mMovementState == ELootMovementState::Attract)
	{
		//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] Attract..."));
		//부드럽게 끌어당겨지도록 위치 보간
		NewLocation = FMath::InterpEaseIn(CurrentLocation, TargetLocation, Alpha, 1.5f);
	}
	//멀어지고 있는 경우
	else if (mMovementState == ELootMovementState::Repel)
	{
		//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] Repel..."));
		//부드럽게 멀어지도록 위치 보간
		NewLocation = FMath::InterpEaseOut(CurrentLocation, mRepelDestLocation, Alpha, 1.5f);

		//Repel 목적지에 도착했는지 확인
		if (FVector(mRepelDestLocation - NewLocation).Length() < 0.01f)
		{
			mMovementState = ELootMovementState::Attract;
			mMovementAlpha = 0.0f;
		}
	}

	SetActorLocation(NewLocation);
}

void ALootBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 풀링을 도입하여 자동 소멸 대신 수동 반납 처리
	if (mElapsedTime >= mLifeTime)
	{
		Deactivate();
	}
	//TODO (승학)  Tick 연산 대체해보는 코드  
	//10배로 주기를  늘려서 연산을 줄여봅니다

	mElapsedTime += DeltaTime;
	
	if (mElapsedTime >= mCustomTickInterval)
	{
		ReplaceTick(mElapsedTime);
		mElapsedTime = 0.f;
	}

	////Debug
	//if (CVarDebugLines.GetValueOnGameThread() == 1)
	//{
	//	//DebugLine 대체
	//	DrawDebugSphere(
	//		GetWorld(),
	//		mDetectionSphere->GetComponentLocation(),
	//		mDetectionSphere->GetScaledSphereRadius(),
	//		10,
	//		FColor::Red,
	//		false,
	//		0.05f,
	//		0,
	//		1.5f
	//	);
	//}

	//if (!bIsAttracting)
	//	return;

	//const FVector TargetLocation = mTarget->GetActorLocation();
	//const FVector CurrentLocation = GetActorLocation();

	//mMovementAlpha += DeltaTime;

	//float Alpha = FMath::Clamp(mMovementAlpha / mTotalTime, 0.0f, 1.0f);
	//FVector NewLocation;

	////끌어당겨지고 있는 경우
	//if (mMovementState == ELootMovementState::Attract)
	//{
	//	//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] Attract..."));
	//	//부드럽게 끌어당겨지도록 위치 보간
	//	NewLocation = FMath::InterpEaseIn(CurrentLocation, TargetLocation, Alpha, 1.5f);
	//}
	////멀어지고 있는 경우
	//else if (mMovementState == ELootMovementState::Repel)
	//{
	//	//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] Repel..."));
	//	//부드럽게 멀어지도록 위치 보간
	//	NewLocation = FMath::InterpEaseOut(CurrentLocation, mRepelDestLocation, Alpha, 1.5f);

	//	//Repel 목적지에 도착했는지 확인
	//	if (FVector(mRepelDestLocation - NewLocation).Length() < 0.01f)
	//	{
	//		mMovementState = ELootMovementState::Attract;
	//		mMovementAlpha = 0.0f;
	//	}
	//}

	//SetActorLocation(NewLocation);

	
}

//처음 플레이어를 감지하여 Tick()에서 이동을 시작할 수 있게 세팅하는 함수
void ALootBase::OnFirstOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] OnFirstOverlapBegin Called"));

	if (bIsAttracting)
		return;

	APlayerCharacter* PC = Cast<APlayerCharacter>(OtherActor);
	if (!PC)
		return;

	bIsAttracting = true;

	mTarget = PC;

	mMovementState = ELootMovementState::Repel;

	mRepelDestLocation = GetActorLocation() + (GetActorLocation() - mTarget->GetActorLocation()).GetSafeNormal() * 500;
	mRepelDestLocation.Z = 0.0;
}

//플레이어와 충분히 가까워졌을 때 경험치를 넘기고 Destroy하는 함수
void ALootBase::OnSecondOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UE_LOG(LogTemp, Warning, TEXT("[ALootBase] OnSecondOverlapBegin Called"));

	// TODO(승학)  루팅 오브젝트 구현 NICE 입니다 이제 경험치 이펙트로 전달하겠습니다 
	// 다음은 경험치를 게임플레이 이펙트 (GE) 방식으로 넘기고 처리하기 위한 코드입니다

	if (APlayerCharacter* PC = Cast<APlayerCharacter>(OtherActor))
	{
		if(UAbilitySystemComponent* ASC = PC->GetAbilitySystemComponent())
		{ 
			// 이펙트로 넘기기 위한 핸들 구조를 생성합니다
			// 1. EffectContext 생성
			FGameplayEffectContextHandle EffectContext = ASC->MakeEffectContext();
			EffectContext.AddSourceObject(this);  // 자신을 소스로 지정

			// 2. SpecHandle 생성
			//FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(UGameplayEffectExpPickup::StaticClass(), 1.0f, EffectContext);
			// TODO(승학) 데이터 넘기는 이펙트 클래스를  유연하게 받을 수 있도록 멤버변수로 교체했습니다
			FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(mDataEffectClass, 1.0f, EffectContext);

			if (!SpecHandle.IsValid())
				return;

			//전달할 경험치 및 태그 설정
			SpecHandle.Data->SetSetByCallerMagnitude(
				// TODO(승학)  데이터 넘기는 태그를 유연하게 받을 수 있도록 (자손 클래스에서 재정의만 할 수 있도록) 멤버 변수로 교체했습니다
				//FGameplayTag::RequestGameplayTag(FName("Data.ExpValue")), 
				FGameplayTag::RequestGameplayTag(mSetByCallerTagName),
				mLootValue * mMagnitude);

			//게임플레이이펙트로 넘기기
			ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

		}
	}

	//임무를 다한 녀석의 처리 (풀링 기법인 경우 재정의)
	Deactivate();

}

void ALootBase::Deactivate()
{
	// 기본은 제거 
	// 자손들이 재정의하고 부모 함수를 호출하지 않으면 
	// 풀링 기법에서도 영향 안받고 이 함수를 쓸 수 있음
	Destroy();
}