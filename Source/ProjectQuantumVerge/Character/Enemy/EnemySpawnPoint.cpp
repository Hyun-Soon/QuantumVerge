// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawnPoint.h"
#include "EnemyBase.h"


// Sets default values
AEnemySpawnPoint::AEnemySpawnPoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	mRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	SetRootComponent(mRoot);

	//에디터 모드에서 방향을 볼 수 있도록 
	// 화살하나를 생성하고 모양과 충돌등을 정의한다
#if WITH_EDITORONLY_DATA

	mArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("DirectionArrow"));

	mArrow->ArrowColor = FColor(255, 0, 255);	//색상을 지정한다
	mArrow->bTreatAsASprite = true;				//화살표를 2D 스프라이트로 보이게 한다
	mArrow->bIsScreenSizeScaled = true;			//화살표의 크기가 화면 크기에 따라 조정된다.
	mArrow->SetSimulatePhysics(false);			//물리연산 끔

	mArrow->SetupAttachment(mRoot);				//mRoot 로 부착한다

	mRoot->bVisualizeComponent = true;
#endif

	

	//스폰 시 재생할 파티클을 로드한다
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem>
		SpawnParticleAsset(TEXT(
			"/Script/Niagara.NiagaraSystem'/Game/VFX/Basic_VFX/Niagara/NS_Basic_15.NS_Basic_15'"));
	//성공하면 들고 있게 한다
	if (SpawnParticleAsset.Succeeded())
		mSpawnParticle = SpawnParticleAsset.Object;
}

void AEnemySpawnPoint::ClearSpawnMonster()
{
	mSpawnMonster = nullptr;

	if (mSpawnTime > 0.f)						//스폰시간이 0 보다 크면 타이머를 설정한다
	{
		//타이머 매니저 객체를 리턴받는다
		//타이머를 설정한다 
		GetWorldTimerManager().SetTimer(
			mSpawnTimer,									//타이머를 지정할 곳이다 
			this,													//타이머가 완료되었을 때 호출될 곳이다
			&AEnemySpawnPoint::SpawnTimer,	//타이머 완료시 호출할 함수를 정한다
			mSpawnTime,									// 타이머의 길이를 정한다
			false);												//반복 실행 여부를 설정한다
	}

	else
		SpawnMonster();							//그렇지 않으면 몬스터를 스폰한다
}

// Called when the game starts or when spawned
void AEnemySpawnPoint::BeginPlay()
{
	Super::BeginPlay();
	
	SpawnMonster();
}

// Called every frame
void AEnemySpawnPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemySpawnPoint::SpawnTimer()
{
	//타이머를 제거한다
	GetWorldTimerManager().ClearTimer(mSpawnTimer);

	//몬스터를 생성한다
	SpawnMonster();
}

void AEnemySpawnPoint::SpawnMonster()
{
	//if (!IsValid(GetWorld()))
//{
//	// 안전하게 리턴 또는 대체 처리
//	return;
//}
//편집 상태에서 엑터가 어느 방향을 보고 있는지 알 수 있게끔 처리한다
	if (IsValid(mSpawnMonster))
	{
		//UGameplayStatics::SpawnEmitterAtLocation(
		//	GetWorld(),
		//	mSpawnParticle,
		//	GetActorLocation());
		if (mSpawnParticle)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				GetWorld(),
				mSpawnParticle,
				GetActorLocation(),
				FRotator::ZeroRotator
			);
		}
	}

	FActorSpawnParameters	param;
	//충돌이 된다면 그렇지 않은 위치로 스폰하게 끔 한다
	param.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	//루트컴포넌트의 지점이 중간정도에 있기 때문에 처리해야 한다.
	//캡슐의 절반 높이만큼 조정해준다
	FVector	SpawnLocation = GetActorLocation();

	//1. CDO 를 들고 온다
	AEnemyBase* CDO = mSpawnClass->GetDefaultObject<AEnemyBase>();

	//2. 캡슐 높이를 가져오고 그 절반값을 가져온다
	if (IsValid(CDO))
	{
		UCapsuleComponent* Capsule = Cast<UCapsuleComponent>(CDO->GetRootComponent());

		SpawnLocation.Z += Capsule->GetScaledCapsuleHalfHeight();
	}

	//계산한 값을 기준으로 몬스터를 스폰한다
	mSpawnMonster = GetWorld()->SpawnActor<AEnemyBase>(
		mSpawnClass,
		SpawnLocation,
		GetActorRotation(),
		param);

	//스폰된 몬스터에 스폰포인트 기억 시킴 (몬스터 소멸시 이 스폰포인트 다시 작동시켜야 함)
	mSpawnMonster->SetSpawnPoint(this);

}
