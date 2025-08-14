#include "EnemyBase.h"
#include "EnemyController.h"

#include "Player/PlayerCharacter.h"
#include "SkillManagerComponent.h"
#include "GameplayController.h"

#include "EnemySpawnPoint.h"
#include "GAS/Effects/Damage/GameplayEffectDamagePhysical.h"

#include "Abilities/Enemy/EnemyCollisionAbility.h"

#include "Loot/LootExp.h"
#include "Loot/LootNeutra.h"

#include "UI/HUD/FloatingCombatText.h"
#include "UI/HUD/GameplayHUD.h"
#include "UI/HUD/FloatingHPBar.h"
#include "UI/WidgetManager.h"

#include "Pooling/EnemyHPBarPoolManager.h"
#include "Pooling/FloatingCombatTextPoolManager.h"
#include "Pooling/LootExpPoolManager.h"
#include "Pooling/LootNeutraPoolManager.h"

#include "GameplaySystem/EnemySpawnManager.h"
#include "GameplaySystem/LevelTransitionManager.h"
#include "GameplaySystem/CombatStatsSubsystem.h"

// Sets default values
#include "CustomGameInstance.h"

//UFXManagerSubsystem* AEnemyBase::mFXManager = nullptr;

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AEnemyController::StaticClass();

	//Enemy Data Table Import
	static ConstructorHelpers::FObjectFinder<UDataTable> EnemyDataTable(TEXT("/Script/Engine.DataTable'/Game/Blueprint/EnemyData/DTEnemyAttribute.DTEnemyAttribute'"));
	if (EnemyDataTable.Succeeded())
		mEnemyDataTable = EnemyDataTable.Object;

	mDTKey = FName(GetClass()->GetName());

	//Collision Setting
	mSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	mSphere->SetVisibility(true);
	SetRootComponent(mSphere);
	mSphere->OnComponentBeginOverlap.AddDynamic(this, &AEnemyBase::OnOverlapBegin);
	mSphere->OnComponentEndOverlap.AddDynamic(this, &AEnemyBase::OnOverlapEnd);
	mSphere->SetGenerateOverlapEvents(true);
	mSphere->SetSphereRadius(51.254768f);
	mSphere->SetCollisionProfileName(TEXT("EnemyLive"));



	//Outline 표시를 위한 투명 Sphere static mesh
	mSphereMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SphereStaticMesh"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh>	SphereMeshAsset(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (SphereMeshAsset.Succeeded())
		mSphereMeshComp->SetStaticMesh(SphereMeshAsset.Object);
	mSphereMeshComp->SetupAttachment(RootComponent);
	mSphereMeshComp->SetCollisionProfileName(TEXT("IgnoreComponent"));
	static ConstructorHelpers::FObjectFinder<UMaterial>	SphereOutlineMaterial(TEXT("/Script/Engine.Material'/Game/Materials/EnemyMaterials/M_EnemyOutline.M_EnemyOutline'"));
	if (SphereOutlineMaterial.Succeeded())
		mSphereMeshComp->SetMaterial(0, SphereOutlineMaterial.Object);



	
	//FloatingPawnMovement
	mMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingPawnMovement"));
	mMovement->SetUpdatedComponent(mSphere);
	mMovement->bAutoActivate = true;


	//GAS
	mASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));
	mAttributes = CreateDefaultSubobject<UEnemyAttributeSet>(TEXT("AttributeSet"));
	mASC->AddAttributeSetSubobject<UEnemyAttributeSet>(mAttributes); 

	//GameplayEffect
	mCollisionDamageEffectClass = UGameplayEffectDamagePhysical::StaticClass();
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	//mSphere->bReceivesDecals = false; 

	//바로 충돌 가능하게 초기화
	mTimeSinceLastAttack = mCollisionAttackInterval;

	SetDynamicMaterialAndColorTheme();

	mASC->InitAbilityActorInfo(this, this);

	//Attribute 초기화
	InitEnemy();

	//Ability Timer 등록
	StartEnemyAbilities();

	APlayerCharacter* Character = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if (IsValid(Character))
		mTarget = Character;
	else
		UE_LOG(LogTemp, Error, TEXT("[EnemyBase] mTarget is Null"));

	//Tick 대신 타이머 기반으로 이동 함수 호출 주기 경량화 
	GetWorld()->GetTimerManager().SetTimer(mTimerMoveTo, this, &AEnemyBase::MoveToPlayer, 0.36f, true);


	// TODO(승학) 
	// HP 변동 델리게이트 ---> 2025 08 02 복원  
	//  통계를 내기위해 여기서 태그로 소팅하고 데미지량을 산출하여 기록함
	// 지속시간이 있는 이펙트는 PostEffect 에 들어가지 않기 떄문에 HP 델리게이트만 처리할 수 있어요
	mASC->GetGameplayAttributeValueChangeDelegate(mAttributes->GetHPAttribute()).AddUObject(this, &AEnemyBase::OnHPChanged);

	// TODO(승학) 이 에너미에 적용되는 태그에 자동 반응하는 델리게이트 만들기
	// 아래처럼 만들면 됩니다. 
	// 특정 태그가 이 에너미에 적용될 때 반응할 수 있는 기능을 구현할 수 있습니다. 
	// Instant도 해당 프레임 까지는 들고있어서 처리 가능
	// 제거와 추가 모두 반응하기 때문에 내부에서 제거인지 추가인지 정확하게 체크해야합니다.
	if (mASC)
	{
		// 태그 델리게이트 등록 구역
		//1. Death Tag 시 델리게이트 
		FGameplayTag DeathTag = TAG_STATE("Dead");
		mASC->RegisterGameplayTagEvent(DeathTag, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &AEnemyBase::OnDeath);
				
		// 3. 모든 태그 추가 제거 델리게이트 ( FCT 에 띄우려고 바인딩합니다)
		// 모든 태그컨테이너 변경 델리게이트로 FCT 에 상태이상 띄울겁니다
		mASC->RegisterGenericGameplayTagEvent().AddLambda(
			[this](const FGameplayTag Tag, int32 NewCount)
			{				
				if (Tag.RequestDirectParent() == TAG_STATE("") && NewCount > 0)    // 상태이상태그이고  추가된 것 인지 확인
				{
					FString Message = FCombatTextUtility::ConvertStateTagToMessage(Tag);
					FLinearColor FCTColor = FCombatTextUtility::ConvertStateTagToLinearColor(Tag);

					if (!Message.IsEmpty())
					{
						ActivateOrUpdateFCTWidget(Message, FCTColor);
					}
				}
			});

		// 4. 전체 멈춤 태그 (게임 플로우 제어를 위한 태그입니다 플레이어및 에너미 모두 적용)
		mASC->AddLooseGameplayTag(FGameplayTag::RequestGameplayTag("System.Freezeable.Enemy"));

		mASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag("System.Freeze"), EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &AEnemyBase::OnFreezeTagChanged);

		mASC->RegisterGameplayTagEvent(TAG_STATE("Confused"), EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &AEnemyBase::OnConfusionTagChanged);

	}
}

void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// TODO (승학) 
	// 기절을 어빌리티에 블록대상으로 등록하셨다면 어빌리티쪽은 막히겠지만 틱은 동작이 안막히기에 추가합니다
	// 기절이면 아무것도 하지 않음 (일단 움직임 봉쇄)
	if(mASC->GetTagCount(TAG_STATE("Stunned")) > 0)
		return;

	mMovement->AddInputVector(mDirectionToPlayer);

	mTimeSinceLastAttack += DeltaTime;
	//충돌 공격
	if (mCollidingActor)
	{
		if (mTimeSinceLastAttack >= mCollisionAttackInterval)
		{
			mTimeSinceLastAttack = 0.0f;

			UGameplayEffectLibrary::ApplyDamageEffect(this, mTarget, UGameplayEffectDamagePhysical::StaticClass(), mAttributes->GetBaseDamage());
		}
	}

}

UAbilitySystemComponent* AEnemyBase::GetAbilitySystemComponent() const
{
	return mASC;
}

void AEnemyBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	//// CollisionAbility 사용 방식
	//APlayerCharacter* PC = Cast<APlayerCharacter>(OtherActor);
	//if (!PC)
	//	return;

	//FGameplayEventData EventData;
	//EventData.Target = OtherActor;
	//EventData.Instigator = this;
	//EventData.EventTag = FGameplayTag::RequestGameplayTag(TEXT("Skill.EnemyCollision"));

	////동적할당을 했지만 어빌리티가 내부적으로 SharedPtr을 이용하여 관리하기 때문에 메모리는 알아서 제거된다.
	//FGameplayAbilityTargetData_SingleTargetHit* TargetData = new FGameplayAbilityTargetData_SingleTargetHit(SweepResult);
	//EventData.TargetData.Add(TargetData);

	//// EnemyBase(this)의 ASC에게 이벤트를 보낸다. 
	//// this의 ASC에 EventData.EventTag를 TriggerTag로 등록한 Ability가 있다면, Ability가 발동된다.
	//UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, EventData.EventTag, EventData);
	if (OtherActor && Cast<APlayerCharacter>(OtherActor))
		mCollidingActor = OtherActor;
	//bIsColliding = true;
	
}

void AEnemyBase::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && Cast<APlayerCharacter>(OtherActor))
		mCollidingActor = nullptr;
	//bIsColliding = false;
}

// 승학
//  타이머에 의해 경량화 되어 호출되며  이동할 방향과 크기(속도)를 저장합니다. 
//  *  방향 -> 플레이어로 
//  *  속도 -> 이 객체의 어트리뷰트셋의 BaseSpeed 값
// 이후 Tick 마다 이 값을 기준으로 이동시킵니다.
void AEnemyBase::MoveToPlayer()
{
	if (!IsValid(mTarget) || !IsValid(mAttributes))
	{
		UE_LOG(LogTemp, Warning, TEXT("Trying Moving :: %s :: failed to Initialize"), *GetName());
		return;
	}
	
	if (bIsConfused)
		return;

	mMovement->MaxSpeed = mAttributes->GetBaseSpeed();

	FVector Dir = (mTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal();

	mDirectionToPlayer = Dir * mMovement->MaxSpeed;

	//Debug
	{
#if WITH_EDITOR

		if (CVarDebugLines.GetValueOnGameThread() == 1) // 값이 1이면 디버그 출력
		{
			float Radius = mSphere->GetScaledSphereRadius();
			DrawDebugSphere(GetWorld(), GetActorLocation(), Radius, 10, mDebugColor);
		}
#endif
	}
}

///////////////////////////////
// [HP 바 위젯 대여 및 활성화]  시작
// Author : 승학
// Date : 2025-07-15
///////////////////////////////
void AEnemyBase::ActivateOrUpdateHPBar(float HP, float MaxHP)
{
	// 에너미가 표시할 유효범위에 있는지 검사
	FVector2D ScreenPos = CWidgetManager::GetInst()->WorldToDesignScreen(this, 30.f);
	if (ScreenPos.IsZero())
		return;

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);

	if (ScreenPos.X < 0 || ScreenPos.Y < 0 ||
		ScreenPos.X > ViewportSize.X || ScreenPos.Y > ViewportSize.Y)
	{
		return;
	}

	// 이미 등록된 경우는 갱신만 한다
	if (mFloatingHPBar)
	{
		mFloatingHPBar->SetHPBar(HP, MaxHP);
		return;
	}

	// 등록된 HP바가 없으면 풀에서 꺼내와서 등록한다
	if (AEnemyHPBarPoolManager* HPBarPool = AEnemyHPBarPoolManager::GetHPBarPool(GetWorld()))
	{
		if (UFLoatingHPBar* HPBar = HPBarPool->GetInactiveHPBar())
		{	// 이 엑터에 HPBar 주소 기억 시키기

			HPBarPool->ActivateHPBar(HPBar, this);
			mFloatingHPBar = HPBar;
			mFloatingHPBar->SetHPBar(HP, MaxHP);
		}
	}
}

///////////////////////////////
// [전투메시지 위젯 대여 및 활성화]  시작
// Author : 승학
// Date : 2025-07-15
///////////////////////////////
void AEnemyBase::ActivateOrUpdateFCTWidget(float Damage, FLinearColor DamageColor)
{
	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (!FXManager->IsDamageDisplayEnabled())
		return;

	// 1. 이 기능을 위한 디펜던시 점검
	AFloatingCombatTextPoolManager* FCTPool = AFloatingCombatTextPoolManager::GetFCTPool(GetWorld());
	if (!FCTPool) 
		return;

	// 에너미가 표시할 유효범위에 있는지 검사
	FVector2D ScreenPos = CWidgetManager::GetInst()->WorldToDesignScreen(this, 30.f);
	if (ScreenPos.IsZero()) 
		return;

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);

	if (ScreenPos.X < 0 || ScreenPos.Y < 0 ||
		ScreenPos.X > ViewportSize.X || ScreenPos.Y > ViewportSize.Y)
	{
		return; 
	}

	// 2. 기존의 것을 써야하는지 새로 대여받아야 하는지 결정
	UFloatingCombatText* FCTWidget = nullptr;
	
		FCTWidget = FCTPool->GetInactiveFCT();
		if (!FCTWidget)
			return;

		FCTPool->ActivateFCT(FCTWidget, this);
		mFCTWidgets.Add(FCTWidget);

	// 3. 결정된 위젯을 사용하여 데미지 텍스트 초기화
	float PercentDealt = Damage / mAttributes->GetHPMax();
	// 데미지 텍스트 애니메이션 강도 결정
	float AnimStrength = FAnimMathUtility::CalcAnimStrengthFromPercentDamage(FMath::Abs(PercentDealt));
	
	FCTWidget->PlayFloatAnimation(Damage, DamageColor, AnimStrength);
	FCTWidget->UpdateScreenPosition(ScreenPos);
}

void AEnemyBase::ActivateOrUpdateFCTWidget(const FString& AppliedState, FLinearColor TextColor)
{
	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (!FXManager->IsDamageDisplayEnabled())
		return;

	// 1. 이 기능을 위한 디펜던시 점검
	AFloatingCombatTextPoolManager* FCTPool = AFloatingCombatTextPoolManager::GetFCTPool(GetWorld());
	if (!FCTPool)
		return;

	// 에너미가 표시할 유효범위에 있는지 검사
	FVector2D ScreenPos = CWidgetManager::GetInst()->WorldToDesignScreen(this, 30.f);
	if (ScreenPos.IsZero())
		return;

	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);

	if (ScreenPos.X < 0 || ScreenPos.Y < 0 ||
		ScreenPos.X > ViewportSize.X || ScreenPos.Y > ViewportSize.Y)
	{
		return;
	}

	// 2. 기존의 것을 써야하는지 새로 대여받아야 하는지 결정
	UFloatingCombatText* FCTWidget = nullptr;

	FCTWidget = FCTPool->GetInactiveFCT();
	if (!FCTWidget)
		return;

	FCTPool->ActivateFCT(FCTWidget, this);
	mFCTWidgets.Add(FCTWidget);

	// 3. 결정된 위젯을 사용하여 데미지 텍스트 초기화
	// 애니메이션 강도 결정  --> 상태이상은 일단 3.0f 로 통일
	float AnimStrength = 2.0f;

	FCTWidget->PlayFloatAnimation(AppliedState, TextColor, AnimStrength);
	FCTWidget->UpdateScreenPosition(ScreenPos);
}

void AEnemyBase::SetDynamicMaterialAndColorTheme()
{
	//UMaterialInstanceDynamic* DMtrl = mSphere->CreateDynamicMaterialInstance(0);
	//if (DMtrl)
	//	DMtrl->SetVectorParameterValue(FName("EmissiveColor"), mColorTheme);
}

void AEnemyBase::PlayHitNiagara()
{
	if (!mHitEffect.IsNull())
	{
		UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
		if (!FXManager)
		{
			UE_LOG(LogTemp, Error, TEXT("[AEnemyBase::PlayHitNiagara] FXManager is nullptr!!!"));
			return;
		}

		UNiagaraSystem* NiagaraAsset = mHitEffect.Get();
		if (!NiagaraAsset)
		{
			NiagaraAsset = mHitEffect.LoadSynchronous();
		}

		if (NiagaraAsset)
		{
			UNiagaraComponent* Nia = FXManager->SpawnNiagaraAtLocation(
				this,
				TEXT("Hit"),
				NiagaraAsset,
				GetActorLocation(),
				FVector::OneVector * 3,
				mAttributes->GetRadius(),
				FRotator::ZeroRotator,
				mColorTheme
			);
		}
	}

	//if (!mHitEffect.IsNull())
	//	mHitEffect.LoadSynchronous();

	//if(mHitEffect.IsValid())
	//{
	//	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	//	if (!FXManager)
	//	{
	//		UE_LOG(LogTemp, Error, TEXT("[AEnemyBase::PlayHitNiagara] FXManager is nullptr!!!"));
	//		return;
	//	}

	//	UNiagaraComponent* Nia = FXManager->SpawnNiagaraAtLocation(
	//		this,
	//		TEXT("Hit"),
	//		mHitEffect,
	//		GetActorLocation(),
	//		FVector::OneVector * 3,
	//		mAttributes->GetRadius(),
	//		FRotator::ZeroRotator,
	//		mColorTheme
	//	);
	//}
}

template <typename T>
T* AEnemyBase::FindInstancedAbility()
{
	if (!mASC)
		return nullptr;

	for (const FGameplayAbilitySpec& Spec : mASC->GetActivatableAbilities())
	{
		if (Spec.Ability && Spec.Ability->GetClass() == T::StaticClass())
		{
			// InstancedPerActor일 경우 여기서 인스턴스를 얻을 수 있다
			return Cast<T>(Spec.GetPrimaryInstance());
		}
	}

	return nullptr;
}

//NOTE (승학)  사망시 추가 처리할 함수의  예 -> 사망 시 재생할 애니메이션
void AEnemyBase::PlayDeathAnimation()
{
	if (!mDeathEffect.IsNull())
	{
		UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
		if (!FXManager)
		{
			UE_LOG(LogTemp, Error, TEXT("[AEnemyBase::PlayHitNiagara] FXManager is nullptr!!!"));
			return;
		}

		UNiagaraSystem* NiagaraAsset = mDeathEffect.Get();
		if (!NiagaraAsset)
		{
			NiagaraAsset = mDeathEffect.LoadSynchronous();
		}

		if (NiagaraAsset)
		{
			UNiagaraComponent* Nia = FXManager->SpawnNiagaraAtLocation(
				this,
				TEXT("DeathEffect"),
				NiagaraAsset,
				GetActorLocation(),
				FVector(1.0f),
				450.0f,
				FRotator::ZeroRotator,
				mColorTheme
			);
		}
	}
}

//NOTE (승학)  사망시 추가 처리할 함수의  예 -> 아이템드롭 
void AEnemyBase::DropLoot()
{
	//UE_LOG(LogTemp, Warning, TEXT("AEnemyBase :: DropLoot !"));

	// 1. EXP 드롭 계산
	float DropExp = FMath::RandRange(0.0f, 1.0f);

	if(DropExp	<= mExpDropRate)
	{
		// 풀에서 대여하기
		if (ALootExpPoolManager* ExpPoolManager = ALootExpPoolManager::GetPool(GetWorld()))
		{
			// 대여에 성공하면 해당 룻 엑터 초기화하기
			if (ALootExp* Loot = ExpPoolManager->GetInactiveLoot())
			{
				// 소수점 절삭
				float MakeExp = FMath::FloorToFloat(FMath::RandRange(mExpMin, mExpMax));
				// 색상 템플릿 적용
				FLinearColor Color = GetExpColorMatches(MakeExp);

				ExpPoolManager->ActivateElement(Loot, GetActorLocation(), MakeExp, Color);
			}
		}
	}

	//TODO(승학)  뉴트라드롭 (1번 째 리소스)
	// 확률 구하기
	float DropNeutra = FMath::RandRange(0.0f, 1.0f);

	if (DropNeutra <= mNeutraDropRate)
	{
		// 풀에서 대여하기
		if (ALootNeutraPoolManager* PoolManager = ALootNeutraPoolManager::GetPool(GetWorld()))
		{
			// 대여에 성공하면 해당 룻 엑터 초기화하기
			if (ALootNeutra* Loot = PoolManager->GetInactiveLoot())
			{
				// 소수점 절삭
				float MakeValue = FMath::FloorToFloat(FMath::RandRange(mNeutraMin, mNeutraMax));

				PoolManager->ActivateElement(Loot, GetActorLocation(), MakeValue);
			}
		}
	}
}

void AEnemyBase::OnHPChanged(const FOnAttributeChangeData& Data)
{
	if (!Data.GEModData)
	{
		UE_LOG(LogTemp, Warning, TEXT("GEModData is null!"));
		return;
	}
	
	const FGameplayTagContainer DynamicAssetTags = Data.GEModData->EffectSpec.GetDynamicAssetTags();

	for (const FGameplayTag& Tag : DynamicAssetTags)
	{
	//		if (Tag.RequestDirectParent() == TAG_SKILL(""))
		if (Tag.MatchesTag(TAG_SKILL("")))
		{

			if (UCombatStatsSubsystem* StatsSystem = GetGameInstance()->GetSubsystem<UCombatStatsSubsystem>())
			{
				StatsSystem->UpdateCombatStat(Tag, 0, Data.OldValue - Data.NewValue);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("AEnemyBase :: OnHPChanged :: Cannot find CombatStats"));
			}

		}
	}

	// 0 이 되면 죽음 태그 부착
	if (Data.NewValue <= 0.0f && mASC)
		mASC->AddLooseGameplayTag(TAG_STATE("Dead"));
}

void AEnemyBase::OnFreezeTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	bool bIsFrozen = NewCount > 0;
	CustomTimeDilation = bIsFrozen ? 0.0f : 1.0f;
	SetActorTickEnabled(!bIsFrozen);
	// 필요 시 애니메이션 중지, 입력 차단 등 추가
}

void AEnemyBase::OnConfusionTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		bIsConfused = true;

		float Magnitude = 3.0f * mDirectionToPlayer.Length();
		double RandDirX = FMath::FRandRange(0.0, 1.0);
		double RandDirY = FMath::FRandRange(0.0, 1.0);
		FVector RandDir(RandDirX, RandDirY, 0);
		RandDir.Normalize();

		if (FVector::DotProduct(mDirectionToPlayer, RandDir) > 0)
			RandDir *= -1;

		mDirectionToPlayer = Magnitude * RandDir;
	}
	else
	{
		bIsConfused = false;
	}

}


void AEnemyBase::InitEnemy()
{
	if (!mEnemyDataTable)
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyDataTable Not Loaded"));
		return;
	}

	const FEnemyAttributeData* Row = mEnemyDataTable->FindRow<FEnemyAttributeData>(mDTKey, TEXT(""));
	if (!Row)
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyDataTable Has Not Key %s"), *mDTKey.ToString());
		return;
	}

	// GAS 가 권장하는 방식
	FGameplayAttribute HPAttr = UEnemyAttributeSet::GetHPAttribute();
	mASC->SetNumericAttributeBase(HPAttr, Row->HP);
	FGameplayAttribute HPMaxAttr = UEnemyAttributeSet::GetHPMaxAttribute();
	mASC->SetNumericAttributeBase(HPMaxAttr, Row->HP);

	FGameplayAttribute BaseDamageAttr = UEnemyAttributeSet::GetBaseDamageAttribute();
	mASC->SetNumericAttributeBase(BaseDamageAttr, Row->BaseDamage);

	FGameplayAttribute BaseSpeedAttr = UEnemyAttributeSet::GetBaseSpeedAttribute();
	mASC->SetNumericAttributeBase(BaseSpeedAttr, Row->BaseSpeed);

	FGameplayAttribute RadiusAttr = UEnemyAttributeSet::GetRadiusAttribute();
	mASC->SetNumericAttributeBase(RadiusAttr, Row->Size);


	FGameplayAttribute AttackRangeAttr = UEnemyAttributeSet::GetAttackRangeAttribute();
	mASC->SetNumericAttributeBase(AttackRangeAttr, Row->AttackRange);

	FGameplayAttribute SkillCoefAttr = UEnemyAttributeSet::GetSkillCoefAttribute();
	mASC->SetNumericAttributeBase(SkillCoefAttr, Row->SkillCoef);

	mColorTheme = Row->Color;
	mSphere->SetSphereRadius(Row->Size);

	if (Row->AbilityData.Num())
	{
		for (int32 i = 0; i < Row->AbilityData.Num(); i++)
		{
			FEnemyAbilityInfo Info;
			Info.AbilityClass = Row->AbilityData[i].AbilityClass;
			Info.Cooldown = Row->AbilityData[i].Cooldown;
			mAbilityGroups.Add(Info);
		}
	}

	//Mesh 크기 조정
	FVector OrigMeshSize = mSphereMeshComp->GetStaticMesh()->GetBounds().BoxExtent;
	FVector Scale = FVector(Row->Size) / OrigMeshSize;
	mSphereMeshComp->SetWorldScale3D(Scale);

	if (Row->BodyEffect.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[EnemyBase::InitEnemy] Row->BodyEffect is nullptr"));
	}
	else
	{
		mBodyEffect = Row->BodyEffect;
	}

	if (Row->HitEffect.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[EnemyBase::InitEnemy] Row->HitEffect is nullptr"));
	}
	else
	{
		mHitEffect = Row->HitEffect;
	}

	if (Row->DeathEffect.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[EnemyBase::InitEnemy] Row->DeathEffect is nullptr"));
	}
	else
	{
		mDeathEffect = Row->DeathEffect;
	}

	UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (FXManager)
	{
		mNiagaraComp = FXManager->AttachNiagaraTo(this, TEXT("Body"), mBodyEffect, FVector::ZeroVector, FVector::OneVector, 1.0f, FRotator::ZeroRotator, mColorTheme);

		mNiagaraComp->SetWorldScale3D(FVector(Row->NiagaraScale));
	}

	// NOTE 승학 추가
	// 드롭관련 커스텀
	mExpDropRate		= Row->ExpDropRate;
	mExpMin				= Row->ExpMin;
	mExpMax				= Row->ExpMax;
	mNeutraDropRate = Row->NeutraDropRate;
	mNeutraMin			= Row->NeutraMin;
	mNeutraMax			= Row->NeutraMax;

}

void AEnemyBase::OnDeath(const FGameplayTag Tag, int32 NewCount)
{
	//UE_LOG(LogTemp, Warning, TEXT("AEnemyBase :: OnHPChanged!"));
	//사망 태그 설정된 경우 처리하기
	// NOTE 
	// AttributeSet 클래스 내부에서 HP 변동 직후 호출되는 함수에서 정의된 내역에 따라 
	// 현재HP 가 0 이하인경우  이 태그가 설정되어집니다. 
	// 이 델리게이트 또한 어트리뷰트의 HP 변동에의해 자동으로 호출되므로 여기서 사망처리 (이펙트 및 지연 destroy 등) 을 자동으로 할 수 있습니다.

	// 사망 태그가 붙은경우 (1 이상)
	if (NewCount > 0)
	{
		// 혹시몰라 중복 진입방지용 플래그 (멤버로 선언해두었습니더)
		if (!bIsDead)
		{
			bIsDead = true;

			PlayDeathAnimation();
			//DisableInput();
			DropLoot();

			//콜리전 프로파일 -> 오버렙 안되게 처리
			mSphere->SetCollisionProfileName(TEXT("EnemyOnDeath"));
			mSphere->SetGenerateOverlapEvents(false);

			// 예약된 시간 후 엑터 삭제 (이펙트 재생 시간 여유 주기 위함)
			SetLifeSpan(0.3f);
		}
	}
}


void AEnemyBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	//Ability 모두 제거
	ClearEnemyAbilities();

	// NOTE (승학)
	// HPBar 위젯 제거
	//     -> 에너미와  생명주기를 함께하므로 특별한 후 처리  필요없고
	// 같은 프레임에 풀에 반환하면 끝남
	if (mFloatingHPBar)
	{	
		//반납을 위해 사용 중 값 초기화 및 안보이게함
		mFloatingHPBar->Destroy();
	}

	// TODO (승학) 
	// FCT 는 재생을 다하면 자동 반납인데, 이 에너미가 죽으면 댕글링 포인터 방지를 위해 
	// 내부에서 추적중인  mTrackedEnemy 값을 리셋해줘야 안전하게 남은 에니메이션을 작동하기 위한 틱 처리가능
	// 에너미가 애니메이션 재생 중에 먼저 죽으면 그 값을 정리하기 위한 코드입니다
	// FCT 내부에는 이 값에 대응하기 위한 방어코드가 마련되어있음
	for (UFloatingCombatText* FCT : mFCTWidgets)
	{
		// 목록의 FCT 중 아직 살아있는 것들만 댕글링 포인터 방지 처리
		if (IsValid(FCT) && FCT->bIsActive) 

			FCT->OnTrackedEnemyDestroy();
		//UE_LOG(LogTemp, Warning, TEXT("%s Destoyed! :: Deactivate FCT [%s] !"), *GetName(), *FCT->GetName());
	}
	
	//타이머 제거
	GetWorld()->GetTimerManager().ClearTimer(mTimerMoveTo);

	// 스폰 매니저 방식
	if (ULevelTransitionManager* LevelTransitionManager = ULevelTransitionManager::GetLevelTransitionManager(GetWorld()))
	{
		if (UEnemySpawnManager* EnemySpawnManager = LevelTransitionManager->GetEnemySpawnManager())
		{
			// 스폰 매니저에게 제거 되었음을 알린다 (-카운트 하여 스폰 수량 유지하는데 쓰임)
			EnemySpawnManager->NotifyEnemyDestroyed(mPhaseIndexrSpawned, this->GetClass());
		}
	}
	
	// 스폰 포인트 방식
	// 파괴된 경우 재스폰 
	if (EndPlayReason == EEndPlayReason::Destroyed && IsValid(mSpawnPoint))
	{
		mSpawnPoint->ClearSpawnMonster();
	}
}

void AEnemyBase::StartEnemyAbilities()
{
	if (mAbilityGroups.Num() <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[AEnemyBase] mAbilityGroups Num : 0"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("[AEnemyBase] StartEnemyAbilities Called"));
	/*FGameplayAbilitySpecHandle Handle =  mASC->GiveAbility(FGameplayAbilitySpec(T::StaticClass(), 1, 0));
	bool IsInstanced = mASC->TryActivateAbility(Handle);*/
	UE_LOG(LogTemp, Warning, TEXT("[AEnemyBase] mAbilityGroups Num : %d"), mAbilityGroups.Num());

	for (int32 i = 0; i < mAbilityGroups.Num(); i++)
	{
		const FEnemyAbilityInfo& AbilityInfo = mAbilityGroups[i];

		if (!AbilityInfo.AbilityClass)
			continue;

		// 어빌리티 부여
		FGameplayAbilitySpecHandle Handle = mASC->GiveAbility(
			FGameplayAbilitySpec(AbilityInfo.AbilityClass, 1, static_cast<int32>(i))
		);

		// 어빌리티 핸들 저장 (필요시)
		mAbilityGroups[i].AbilityHandle = Handle;

		// Cooldown 주기로 타이머 등록
		if (AbilityInfo.Cooldown <= 0.0f)
		{
			ActivateAbilityByIndex(i);
		}
		else
		{
			GetWorldTimerManager().SetTimer(
				mAbilityGroups[i].AbilityTimer,
				FTimerDelegate::CreateUObject(this, &AEnemyBase::ActivateAbilityByIndex, i),
				AbilityInfo.Cooldown,
				true // 반복
			);
		}
	}

	/*
	* 여기서 바로 Instance를 확인하려 했지만
	* if (Spec && Spec->Ability && Spec->Ability->IsInstantiated())
	* 위의 마지막 조건에서 바로 인스턴스를 받을 수 없었음.
	*
	* 바로 생성되지 않는듯함.
	* 안전하게 Ability::ActivateAbility()에서 Instance를 Enemy로 넘겨줌
	*/
}

void AEnemyBase::ActivateAbilityByIndex(int32 Index)
{
	{
		if (!mASC || !mAbilityGroups.IsValidIndex(Index))
			return;

		FEnemyAbilityInfo& Info = mAbilityGroups[Index];

		if (!Info.AbilityClass)
			return;

		// 어빌리티 핸들 사용
		if (!Info.AbilityHandle.IsValid())
		{
			// 핸들 유효하지 않으면 다시 등록 (예외 처리용)
			Info.AbilityHandle = mASC->GiveAbility(
				FGameplayAbilitySpec(Info.AbilityClass, 1, Index)
			);
		}

		bool TryActivateResult = mASC->TryActivateAbility(Info.AbilityHandle);
		if (!TryActivateResult)
			UE_LOG(LogTemp, Warning, TEXT("[AEnemyBase] TryActivateAbility Failed : %s"), *Info.AbilityClass->GetName());
	}
}
