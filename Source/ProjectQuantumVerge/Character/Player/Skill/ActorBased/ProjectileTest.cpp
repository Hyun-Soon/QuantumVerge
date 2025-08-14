// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileTest.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"

#include "GameplayHUD.h"
#include "WidgetManager.h"

#include "Enemy/EnemyBase.h"
#include "Damage/GameplayEffectDamagePhysical.h"

#include "PlayerCharacter.h"
#include "SkillManagerComponent.h"

// Sets default values
AProjectileTest::AProjectileTest()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//콜리전 구역 생성 및 정의
	mCollisionArea = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionArea"));
	mCollisionArea->InitSphereRadius(20.0f);
	mCollisionArea->SetCollisionProfileName(TEXT("PlayerProjectileOverlap"));
	mCollisionArea->SetGenerateOverlapEvents(true);
	mCollisionArea->OnComponentBeginOverlap.AddDynamic(this, &AProjectileTest::OnOverlapBegin);
	RootComponent = mCollisionArea;

	// 이동 관련 속성
	mMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	/*mMovement->InitialSpeed = 1500.f;
	mMovement->MaxSpeed = 1500.f;*/
	mMovement->ProjectileGravityScale = 0.0f;
	mMovement->bRotationFollowsVelocity = true;

	//TODO (승학) 풀링 방식으로 변환하여 주석처리해둠 나중에 제거
	//최적화 -> 자동 소멸     시간 x 거리 -> 사거리 
	//InitialLifeSpan = 2.4f;		

	for (int32 i = 0; i < NUM_NIAGARA_COMPONENT; ++i)
	{
		//풀링으로 바꾼 이후 코드
		FString CompName = FString::Printf(TEXT("NiagaraComp_%d"), i);
		mNiagaraComponents[i] = CreateDefaultSubobject<UNiagaraComponent>(*CompName);

		mNiagaraComponents[i]->SetupAttachment(RootComponent);       // Root에 연결
		mNiagaraComponents[i]->SetAutoActivate(false);               // 기본 꺼둠
		mNiagaraComponents[i]->SetRelativeLocation(FVector::ZeroVector);

	}

}

//투사체 정보 셋업
void AProjectileTest::InitProjectile(UPlayerSkillData* SkillData, AActor* OwnerActor, const FSkillUpgradeValues CurrentUpgrades)
{
	// =========================
	// >>> 스킬 업그레이드 반영 (UPGRADE)
	// =========================
	mCurrentUpgrades = CurrentUpgrades;

	//mDirection = Direction.GetSafeNormal();
	mSkillData = SkillData;
	mSourceActor = OwnerActor;

	if(mCollisionArea)
		// (UPGRADE)업그레이드 반영한 범위
		mCollisionArea->SetSphereRadius(SkillData->AreaRadius * (1 + mCurrentUpgrades.AddedRadius) , true);

	//if (mNiagaraComponent)
	//	mNiagaraComponent->SetWorldScale3D(FVector(SkillData->AreaRadius));

	mMovement->InitialSpeed = SkillData->InitialSpeed;
	mMovement->MaxSpeed = SkillData->MaxSpeed;

	// 스킬VFX 바인딩된 수 만큼 
	// 나이아가라 컴포넌트 생성 및 설정  --> 투사체가 많을 수 있어 하나의 몸통에 여러개의 나이아가라 이펙트를 붙이는건 좀 무거울 수 있습니다. 투사체가 적거나 나이아가라 자체가 가벼운 것들은 크게 상관없음 .
	int32 VfxCount = SkillData->ProjectileVFXs.Num();

	//스킬 데이터를 읽어서 설정한 나이아가라 바디 이펙트 만큼 컴포넌트 생성 후 부착, 
	// 개별적으로 설정한 사이즈와 색상까지 모두 적용한다. (색상은 나이아가라 내부에 사용자 패러미터가 있어야만 가능)
	if(VfxCount > 0)
	{
		for (int32 i = 0; i < VfxCount; ++i)
		{
			if (i < UE_ARRAY_COUNT(mNiagaraComponents)
				&& mNiagaraComponents[i]
				&& SkillData->ProjectileVFXs[i].ProjectileVFX)
			{
				mNiagaraComponents[i]->SetAsset(SkillData->ProjectileVFXs[i].ProjectileVFX);
				// (UPGRADE) 범위증가 업그레이드 반영한 나이아가라 스케일
				mNiagaraComponents[i]->SetWorldScale3D(FVector(SkillData->ProjectileVFXs[i].VFXScale * (1 + mCurrentUpgrades.AddedRadius)));
				mNiagaraComponents[i]->SetVariableLinearColor(FName("Color"), SkillData->ProjectileVFXs[i].VFXColor);
				mNiagaraComponents[i]->SetVariableLinearColor(FName("CustomColor"), SkillData->ProjectileVFXs[i].VFXColor);
				mNiagaraComponents[i]->Activate(true);
				
			}
		}
	}
}

void AProjectileTest::ActivateProjectile(UPlayerSkillData* SkillData, AActor* OwnerActor, const FSkillUpgradeValues CurrentUpgrades)
{
	if(mDeactivateTimer.IsValid())
		GetWorldTimerManager().ClearTimer(mDeactivateTimer);

	bIsActive = true;
	// 트레일 문제 해결 -> 보이기 디퍼드  처리 
	GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, & AProjectileTest::DeferredShowProjectile));
	
	mCollisionArea->SetCollisionProfileName(TEXT("PlayerProjectileOverlap"));

	InitProjectile(SkillData, OwnerActor, CurrentUpgrades);

	// 생명주기 타이머 시작
	float LifeTime = SkillData->LifeTime;
	GetWorldTimerManager().SetTimer(mDeactivateTimer, this, &AProjectileTest::DeactivateProjectile, LifeTime, false);
}

void AProjectileTest::DeferredShowProjectile()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
}

void AProjectileTest::DeactivateProjectile()
{

	mPiecedCount = 0;
	mChainedCount = 0;

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorLocation(FVector(0, 0, -99999));
	mCollisionArea->SetCollisionProfileName(TEXT("PlayerProjectileInactive"));
	bIsActive = false;

	for (UNiagaraComponent* Comp : mNiagaraComponents)
	{
		if (Comp)
			Comp->Deactivate();
	}

}

// Called when the game starts or when spawned
void AProjectileTest::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AProjectileTest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

#if WITH_EDITOR
	if (CVarDebugLines.GetValueOnGameThread() == 1) // 값이 1이면 디버그 출력
	{
		//DebugLine 대체
		DrawDebugSphere(
			GetWorld(),
			mCollisionArea->GetComponentLocation(),
			mCollisionArea->GetScaledSphereRadius(),
			10,
			FColor::Red,
			false,
			0.05f,
			0,
			1.5f
		);
	}
#endif
}

void AProjectileTest::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UE_LOG(LogTemp, Warning, TEXT("TestProjectile :: OnOverlapBegin Triggered!!"));
	
	////VFX 생성  -> 몬스터에서 피격 생성
	//if (!mHitVFX)
	//	return;

	//UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), mHitVFX, GetActorLocation());

	if (!mSkillData)
	{
		UE_LOG(LogTemp, Error, TEXT("AProjectileTest :: OnOverlapBegin :: mSkillData is nullptr"));
		return;
	}


	// 1. 대상 Actor가 AbilitySystem을 가지고 있는지 확인
	AEnemyBase* Enemy = Cast<AEnemyBase>(OtherActor);
	if (!Enemy)
		return;

	UAbilitySystemComponent* TargetASC = Enemy->FindComponentByClass<UAbilitySystemComponent>();
	if (!TargetASC)
		return;
	
	//UE_LOG(LogTemp, Warning, TEXT("Applying Effect to ASC Owner: %s"), *TargetASC->GetOwner()->GetName());
	
	// 이펙트를 실행하려면 반드시 스킬데이터에 실제 클래스가 정의되어 있어야 함 
	// 널포인터의 경우 리턴
	int32 EffectCount = mSkillData->SkillEffects.Num();
	if (EffectCount <= 0)
		return;
	
	// 2. EffectContext 생성
	FGameplayEffectContextHandle EffectContext = TargetASC->MakeEffectContext();
	EffectContext.AddSourceObject(this); // 투사체 자신을 소스로 지정

	// 3. 스킬에 할당된 이펙트만큼 반복을 돌며 모든 이펙트를 개별적으로  Spec 생성하여 전달 
	for (int32 i = 0; i < EffectCount; ++i)
	{
		//항목은 있어도 클래스가 지정안된 경우 있을 수 있으니 예외처리 -> 안하면 이건 무조건 크래시입니다..ㅎㅎ
		if (!mSkillData->SkillEffects[i].EffectClass)
			continue;

		// 확률 검사
		if (mSkillData->SkillEffects[i].Probability != -1.0f && mSkillData->SkillEffects[i].Probability < 1.0f && mSkillData->SkillEffects[i].Probability >= 0.0f)
		{
			if (mSkillData->SkillEffects[i].Probability < FMath::RandRange(0.0f, 1.0f))
			{
				// 이펙트 확률에 못들어오면 이 이펙트 무효처리
				continue;
			}
		}

		// SpecHandle 동적 생성 -> 지정한 BP 로 생성할 것입니다
		FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeOutgoingSpec(mSkillData->SkillEffects[i].EffectClass, mSkillData->SkillEffects[i].EffectLevel, EffectContext);

		// SpecHandle 이 유효하지 않으면 이펙트 적용 불가이므로 유효성검사
		if (!SpecHandle.IsValid())
			continue;

		// 4. SetByCaller로 이펙트 크기 전달
		float EffectScale = FMath::RandRange(mSkillData->SkillEffects[i].BaseEffectScaleMin, mSkillData->SkillEffects[i].BaseEffectScaleMax);
		
		// 4.b. 데미지인 경우 -> + 보너스플랫 * (1 + 외부 증가율, 버프 등) * (1 + 업그레이드 증가율)
		if (mSkillData->SkillEffects[i].DataValueTag == TAG("Data.Damage")
			|| mSkillData->SkillEffects[i].DataValueTag == TAG("Data.Damage.Dot"))
		{
			// 보너스플랫
			EffectScale += mCurrentUpgrades.AddedFlatDamage;
			// (UPGRADE)  % 증가 반영
			EffectScale *= (1 + mCurrentUpgrades.AddedDamagePercent);

			// 극성 뒤집기
			EffectScale *= -1.0f;

			// 정수 형태로 보정
			EffectScale = FMath::FloorToFloat(EffectScale);
		}

		// 계산된 스케일러를  SetByCaller 에 최종 결정
		SpecHandle.Data->SetSetByCallerMagnitude(
			mSkillData->SkillEffects[i].DataValueTag, 
			EffectScale * mSkillData->SkillEffects[i].Magnitude);

		// 추가 태그 실행
		SpecHandle.Data->AddDynamicAssetTag(mSkillData->SkillEffects[i].DamageTypeTag);
		SpecHandle.Data->AddDynamicAssetTag(mSkillData->SkillEffects[i].EffectTypeTag);
		SpecHandle.Data->DynamicGrantedTags.AddTag(mSkillData->SkillEffects[i].StateApplyTag);
		
		// 어떤 스킬인지 기록하기 위해 스킬 고유 태그 남김
		SpecHandle.Data->AddDynamicAssetTag(mSkillData->SkillTag);
		
		// 주기 및 지속시간 있는 경우
		if(mSkillData->SkillEffects[i].Duration != -1.0f)
			SpecHandle.Data->SetDuration(mSkillData->SkillEffects[i].Duration, true);
		if(mSkillData->SkillEffects[i].TickInterval != -1.0f)
			SpecHandle.Data->Period = mSkillData->SkillEffects[i].TickInterval;

#if WITH_EDITOR
		// 디버그 -> 전달 실패 시 -999 나옴
		float Damage = SpecHandle.Data->GetSetByCallerMagnitude(
			mSkillData->SkillEffects[i].DataValueTag,
			true, // WarnIfNotFound
			-999.f // DefaultIfNotFound
		);
#endif

		//UE_LOG(LogTemp, Warning, TEXT("Applying GE [%s] with Tag [%s], Damage = %f"),
		//	*SpecHandle.Data->Def->GetName(),
		//	*mSkillData->SkillEffects[i].DataValueTag.ToString(),
		//	Damage);

		// 5. Spec 적용
		TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}

	//타깃이 피격 이펙트 재생하게 함 
	AEnemyBase* EnemyPtr = Cast<AEnemyBase>(OtherActor);

	if (EnemyPtr)
		EnemyPtr->PlayHitNiagara();


	// =========================
	// >>> 파생 투사체 실행 로직
	// =========================
	if (mSkillData->SecondaryProjectileTag != GAMEPLAYTAG_NOEXIST)
	{
		// 데이터 캐시로 부터 해당 태그에 맞는 스킬을 받아온다.
		// 수동으로 TryActivateSkill 호출하기만 하면 된다.  
		// (스킬 데이터 받아서 기존의 스킬 엑티베이션 과정으로 넘기면 끝)

		if (APlayerCharacter* CustomPlayer = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
		{
			if (USkillManagerComponent* SkillManager = CustomPlayer->GetSkillManagerComponent())
			{
				FSecondaryPositionInfo SecondaryPositionInfo;
				SecondaryPositionInfo.Location = GetActorLocation();
				SecondaryPositionInfo.FwdVector = GetActorForwardVector();
				SecondaryPositionInfo.Rotation = GetActorRotation();

				bool IsSucceeded = SkillManager->TryActivateSkill(mSkillData->SecondaryProjectileTag, SecondaryPositionInfo);

				if (!IsSucceeded)
					UE_LOG(LogTemp, Warning, TEXT("Failed to Launch Secondary Projectile :: Something Wrong!"));

			}
		}
	}

	 
	// 6. 조건 부 투사체 제거   관통 검사 -->  체인 검사  ---> 둘다 못하면 파괴
	
	// 관통 부터 시행한다.  관통이 남아있으면 체인은 없다
	// 관통을 다 소모한 상태인가?

	// (UPGRADE)  업그레이드 시스템 추가 적용
	float TotalPierceAvailable = mSkillData->MaxPierceCount + mCurrentUpgrades.AddedPierceCount;
	float TotalChainAvailable = mSkillData->ChainCount + mCurrentUpgrades.AddedChainCount;

	// 관통이 안된다면? -> 체인검사
	if (TotalPierceAvailable <= mPiecedCount)
	{
		// 이제 체인이 가능하면 체인을 수행한다
		if (TotalChainAvailable > mChainedCount)
		{

			FVector Origin = GetActorLocation();

			// 가장 가까운 연쇄가능한 범위내 AEnemyBase 를 찾는다 
			TArray<AActor*> OutActors;
			UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyBase::StaticClass(), OutActors);

			AEnemyBase* NearestTarget = nullptr;
			float ClosestDistanceSqr = FMath::Square(mSkillData->ChainningRange);

			// 가까운 연쇄 가능한 대상 찾기
			for (AActor* Actor : OutActors)
			{
				// 충돌한 대상이거나, 현재 대상인경우 제외한다
				AEnemyBase* It = Cast<AEnemyBase>(Actor);
				if (!It || It == EnemyPtr)							// || mChainedEnemies.Contains(It))
					continue;

				bool IsChainedEnemy = false;

				//이미 연쇄된 대상인지 목록에서 비교 검사
				for (int32 i = 0; i < mChainedCount; ++i)
				{
					if (mChainedEnemies[i].IsValid() && mChainedEnemies[i].Get() == It)
					{
						IsChainedEnemy = true;
						break; // 이미 체인됨
					}
				}

				//이미 연쇄된 대상이면 다음타깃으로 검사 순환
				if (IsChainedEnemy)
					continue;

				// 죽은 상태면 체인 대상에서 제외
				if (It->Tags.Contains(FName("State.Dead")))
					continue;

				// 이상 조건을 다 통과 하면 
				// 이 대상은 체인대상이 될 수 있음. 거리만  요구사항에 맞으면 최종 면접 통과
				// 이제 거리를 구한다
				float DistSqr = FVector::DistSquared(Actor->GetActorLocation(), Origin);
				if (DistSqr <= ClosestDistanceSqr)
				{
					NearestTarget = Cast<AEnemyBase>(Actor);
					ClosestDistanceSqr = DistSqr;
				}
			}

			// 거리 내에 있는 경우 체인을 수행한다 ----->
			// 찾은 대상에게 방향을 바꾼다
			if (NearestTarget)
			{
				// 이 대상을 기억한다
				mChainedEnemies[mChainedCount] = NearestTarget;

				FVector TargetDir = (NearestTarget->GetActorLocation() - Origin).GetSafeNormal();
				TargetDir.Z = 0.0f;

				SetActorRotation(TargetDir.Rotation());

				mProjectileDirection = TargetDir * mSkillData->InitialSpeed;

				mMovement->Velocity = mProjectileDirection;

				++mChainedCount;  // 체인 횟수 계산

				// Hit 사운드 재생
				if (mSkillData->ProjectileHitSound)
				{
					UGameplayStatics::PlaySoundAtLocation(
						GetWorld(),
						mSkillData->ProjectileHitSound,
						GetActorLocation(), 0.3f);
				}

			}

			// 거리내에 대상이 없으면 투사체는 끝난다
			else
			{
				// 히트 사운드 재생
				if (mSkillData->ProjectileHitSound)
				{
					UGameplayStatics::PlaySoundAtLocation(
						GetWorld(),
						mSkillData->ProjectileHitSound,
						GetActorLocation(), 0.3f);
				}
				// 체인할 곳 못찾았으니 사라짐 (관통도안되니까)
				//Destroy(); 

				//파괴가 아니라 비활성화한다 (메모리 풀링방식)
				if (mDeactivateTimer.IsValid())
					GetWorldTimerManager().ClearTimer(mDeactivateTimer);
				DeactivateProjectile();
			}

		}

		// 관통도 안되고 체인이 불가능하다면 안보이게 하고 풀에 반환한다
		else
		{
			// 튕기는 이펙트 등 재생..등
			// 히트 사운드 재생
			if (mSkillData->ProjectileHitSound)
			{
				UGameplayStatics::PlaySoundAtLocation(
					GetWorld(),
					mSkillData->ProjectileHitSound,
					GetActorLocation(), 0.3f);
			}
			//관통도 안되고 체인도 안되니 투사체의 운명은 다했다 -- 파괴한다. 
			//Destroy();

			//파괴가 아니라 비활성화한다 (메모리 풀링방식)
			if (mDeactivateTimer.IsValid())
				GetWorldTimerManager().ClearTimer(mDeactivateTimer);
			DeactivateProjectile();
		}
	}

	// 관통이 된다면 ?
	// 가능한 관통이 남아있으니 피어스 카운트 증가 시키고 방향과 속도를 유지한다
	else
	{
		++mPiecedCount;

		// 히트 사운드 재생
		if (mSkillData->ProjectileHitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(
				GetWorld(),
				mSkillData->ProjectileHitSound,
				GetActorLocation(), 0.3f);
		}
	 }
}
