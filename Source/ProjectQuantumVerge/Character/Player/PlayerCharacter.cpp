// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "PlayerAutoSkill.h"
#include "PlayerAnimInstance.h"

#include "AttributeSets/PlayerSkillAttributeSet.h"

#include "CombatGameMode.h"

#include "WidgetManager.h"
#include "GameplayHUD.h"

#include "Components/SkillManagerComponent.h"
#include "Components/PlayerLevelManager.h"

#include "Pooling/PlayerProjectilePoolManager.h"

#include "GameInstance/CustomGameInstance.h"
#include "PlayerProjectilePoolManager.h"


//주석
// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//**테스트 빌드용 !!  메시 입히기
	static ConstructorHelpers::FObjectFinder<USkeletalMesh>	MeshAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Meshes/CharacterGenerated002/ff1c46f9587a2dfe56421655f191a8f2.ff1c46f9587a2dfe56421655f191a8f2'"));
	//NOTE 기획안하고 똑같은 모델 (애니메이션이 없음)
		/*/Script/Engine.SkeletalMesh'/Game/Meshes/QuantumResiduumAgent/SKM_bf33e28270b57d68c5ff26ef36136e80.SKM_bf33e28270b57d68c5ff26ef36136e80'"));*/
	if (MeshAsset.Succeeded())
		GetMesh()->SetSkeletalMeshAsset(MeshAsset.Object);
	
	// 애님인스턴스 
	static ConstructorHelpers::FClassFinder<UAnimInstance>	AnimInstAsset(TEXT("/Script/Engine.AnimBlueprint'/Game/Characters/Player/Animation/ABPPlayer.ABPPlayer_C'"));
	if (AnimInstAsset.Succeeded())
		GetMesh()->SetAnimInstanceClass(AnimInstAsset.Class);

	GetMesh()->SetupAttachment(RootComponent);
	//충돌 계산하지 않을 모든 컴포넌트 설정
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionProfileName(TEXT("PlayerNoCollision"));
	GetMesh()->SetRelativeLocation(FVector(0, 0, -25.0f));

	//Outline Test
	//GetMesh()->SetRenderCustomDepth(true);
	//GetMesh()->SetCustomDepthStencilValue(1);
	//GetMesh()->SetCustomDepthStencilWriteMask(ERendererStencilMask::ERSM_Default);

	// 캡슐만 데미지 계산 가능한 구역으로 설정
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Player"));
	GetCapsuleComponent()->SetCapsuleRadius(33.487087f); // 53.199829f);
	GetCapsuleComponent()->SetCapsuleHalfHeight(86.35923f); //118.066063f);


	//카메라 컴포넌트 및 스프링암 컴포넌트 생성
	mSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	mSpringArm->SetupAttachment(RootComponent);
	mSpringArm->TargetArmLength = 1500.0f;
	mSpringArm->SetRelativeRotation(FRotator(-65.0f, 0.0f, 0.0f));		//살짝 비스듬한 탑뷰로 변경
	mSpringArm->bDoCollisionTest = false;							//카메라 자동 커팅 OFF (항상 같은 거리 바라보게)
	mSpringArm->bUsePawnControlRotation = false;				//폰에의해 카메라가 회전하지 않도록 처리

	mCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	mCamera->SetupAttachment(mSpringArm);
	mCamera->AspectRatio = 16.0f / 9.0f;
	mCamera->bConstrainAspectRatio = true;


	// 따라다니는 플루어 생성
	mFollowingFloor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FollowingFloor"));
	mFollowingFloor->SetupAttachment(RootComponent);
	mFollowingFloor->SetRelativeLocation(FVector(0, 0, -88.0f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> FloorAsset(TEXT("/Script/Engine.StaticMesh'/Game/Characters/Player/FollowingFloor/SM_PlayerFollowingFloor.SM_PlayerFollowingFloor'"));
	if(FloorAsset.Succeeded())
		mFollowingFloor->SetStaticMesh(FloorAsset.Object);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MeshMtrl(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Characters/Player/MT_FloorFollowingPlayer_Inst.MT_FloorFollowingPlayer_Inst'"));
	if (MeshMtrl.Succeeded())
		mFollowingFloor->SetMaterial(0, MeshMtrl.Object);
	mFollowingFloor->SetCollisionProfileName(TEXT("PlayerNoCollision"));
	mFollowingFloor->SetWorldScale3D(FVector(6.6475f));
	mFollowingFloor->SetEnableGravity(false);
	mFollowingFloor->bApplyImpulseOnDamage = false;
	mFollowingFloor->SetSimulatePhysics(false);

	// 1. 이미시브 라이트 소스 기능 끄기
	//mFollowingFloor->SetCastShadowAsTwoSided(false);
	mFollowingFloor->SetEmissiveLightSource(false); // 에디터용 기능 → 런타임에서는 비노출일 수 있음
	// 2. 다이내믹 간접광 영향 제거
	mFollowingFloor->bAffectDistanceFieldLighting = false;
	// 3. 스태틱 섀도 비활성화
	mFollowingFloor->bCastStaticShadow = false;
	// 4. 볼류메트릭 반투명 섀도 끄기
	mFollowingFloor->bCastVolumetricTranslucentShadow = false;
	// 5. 컨택트 섀도 끄기
	mFollowingFloor->bCastContactShadow = false;
	// 6. 라이팅 채널 전부 비활성화
	mFollowingFloor->LightingChannels.bChannel0 = false;
	mFollowingFloor->LightingChannels.bChannel1 = false;
	mFollowingFloor->LightingChannels.bChannel2 = false;


	//GAS 컴포넌트 생성
	mASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));
	//GAS Attribute 생성
	mAttribute= CreateDefaultSubobject<UPlayerAttributeSet>(TEXT("Attribute"));
	//GAS SkillAttribute 생성
	mSkillAttribute = CreateDefaultSubobject<UPlayerSkillAttributeSet>(TEXT("PlayerSkillAttribute"));
	//어빌리티오토스킬 컴포넌트 생성
	mSkillManager = CreateDefaultSubobject<USkillManagerComponent>(TEXT("SkillManager"));

	// ASC 에 어트리뷰트 셋 추가
	mASC->AddAttributeSetSubobject<UPlayerAttributeSet>(mAttribute);
	mASC->AddAttributeSetSubobject<UPlayerSkillAttributeSet>(mSkillAttribute);

	//TODO(승학)  임시로 키워놓은 사이즈 나중에 재조정해야 함
	GetMesh()->SetWorldScale3D(FVector(1.0f));

	// 텔레포트 데칼 받지 않음
	GetMesh()->bReceivesDecals = false;

	//레벨 매니저
	mLevelManager = CreateDefaultSubobject<UPlayerLevelManager>(TEXT("LevelManager"));

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> LvlUpAsset(TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/DrapEffet/VFX/NE_drop_effects04.NE_drop_effects04'"));
	if (LvlUpAsset.Succeeded())
		mLevelUpVFX = LvlUpAsset.Object;

	//나이아가라컴포넌트

	mNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	mNiagaraComponent->SetupAttachment(GetMesh());
	mNiagaraComponent->SetAutoActivate(false);

	// 레벨업 사운드 (BP 에서 수정할 수 있음)
	static ConstructorHelpers::FObjectFinder<USoundBase> LvlUpSFX(TEXT("/Script/Engine.SoundWave'/Game/Sounds/sfx/cute-level-up-3-189853.cute-level-up-3-189853'"));
	if (LvlUpSFX.Succeeded())
		mLevelUpSFX = LvlUpSFX.Object;
}

void APlayerCharacter::PlayLevelUpVFX()
{
	if (!mLevelUpVFX)
		return;
	
	//UNiagaraFunctionLibrary::SpawnSystemAtLocation(
	//	GetWorld(),
	//	mLevelUpVFX,
	//	GetActorLocation(),
	//	FRotator::ZeroRotator);

	if (!mNiagaraComponent)
		return;
	
	mNiagaraComponent->Deactivate();
	mNiagaraComponent->ResetSystem();
	mNiagaraComponent->SetAsset(mLevelUpVFX);
	mNiagaraComponent->Activate(true);
	mNiagaraComponent->SetWorldScale3D(FVector(3.0f));

	if (mLevelUpSFX)
	{
		UFXManagerSubsystem* FXManager = GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
		if (!FXManager)
			return;

		FXManager->PlaySFXAtLocation(GetWorld(), mLevelUpSFX, GetActorLocation());
	}

}

void APlayerCharacter::OnFreezeTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	bool bIsFrozen = NewCount > 0;
	CustomTimeDilation = bIsFrozen ? 0.0f : 1.0f;
	SetActorTickEnabled(!bIsFrozen);

	// 스킬 컴포넌트 틱 중지
	mSkillManager->SetComponentTickEnabled(!bIsFrozen);
	// 필요 시 애니메이션 중지, 입력 차단 등 추가
}

/*
* [Function] MoveCharacterByInput
* Description: 
*   IAMoveTriggered 로부터 호출됩니다
*   플레이어를 Value 값에 기반하여 이동시킵니다. 
*   Value 는 Vector2D 로 형변환 하여  X, 와 Y 축으로 재해석되며 이동 방향으로 출력됩니다 
*/
void APlayerCharacter::MoveCharacterByInput(const FInputActionValue& Value)
{
	FVector2D	Axis = Value.Get<FVector2D>();

	//UE_LOG(LogTemp, Display, TEXT("APlayerCharacter :: MoveCharacterByInput :: Value[%s]"), *Axis.ToString());

	Axis.Normalize();

	AddMovementInput(FVector(-Axis.X, -Axis.Y, 0));

	//Layer 1 의  머티리얼을 패닝시킴
	float Adjustment = 0.1f;

	// Additive 디버프 누적으로 케릭터 이속이 음수가 될 수 있어 머티리얼 패닝의 최소값은 0으로 제한
	float RemoveedNegativeWalkSpeed = FMath::Max(0.f, GetCharacterMovement()->MaxWalkSpeed);

	mAxisX += Axis.X * RemoveedNegativeWalkSpeed * Adjustment * GetWorld()->GetDeltaSeconds();
	mAxisY += -Axis.Y * RemoveedNegativeWalkSpeed * Adjustment * GetWorld()->GetDeltaSeconds();


	// ---> 구해진 X Y 값으로 머티리얼 패닝시키기
	mFollowingFloor->SetScalarParameterValueOnMaterials(TEXT("MoveX"), mAxisX);
	mFollowingFloor->SetScalarParameterValueOnMaterials(TEXT("MoveY"), mAxisY);
}

void APlayerCharacter::StopMovingInput(const FInputActionValue& Value)
{
	//Layer 1 의  머티리얼 패닝 중단
	//mFollowingFloor->SetScalarParameterValueOnMaterials(TEXT("MoveX"), 0.0f);
	//mFollowingFloor->SetScalarParameterValueOnMaterials(TEXT("MoveY"), 0.0f);
}

/*
* [Function] MoveCharacterByInput
* Description:
*   IAMoveTriggered 로부터 호출됩니다
*   플레이어를 Value 값에 기반하여 이동시킵니다.
*   Value 는 Vector2D 로 형변환 하여  X, 와 Y 축으로 재해석되며 이동 방향으로 출력됩니다
*/
void APlayerCharacter::AimByGamepadInput(const FInputActionValue& Value)
{
	FVector2D	Axis = Value.Get<FVector2D>();

	//UE_LOG(LogTemp, Display, TEXT("APlayerCharacter :: AimByGamepadInput :: Value[%s]"), *Axis.ToString());

	if (!Axis.IsNearlyZero())
	{
		// 입력 벡터를 3D 벡터로 변환 (Z축 고정)
		FVector Direction = FVector(Axis.X, Axis.Y, 0.f).GetSafeNormal();

		// 방향 → 회전값
		FRotator TargetRotation = Direction.Rotation();

		// Y축 정렬된 메시 보정 (Yaw 기준 90도 차이)
		FRotator AdjustedRotation = TargetRotation;
		AdjustedRotation.Yaw -= 90.f;

		// 현재 회전값
		FRotator CurrentRotation = GetMesh()->GetComponentRotation();

		float DeltaTime = GetWorld()->GetDeltaSeconds();

		// 부드럽게 보간
		FRotator SmoothRotation = FMath::RInterpTo(CurrentRotation, AdjustedRotation, DeltaTime, 10.f);

		// 회전 적용
		GetMesh()->SetWorldRotation(SmoothRotation);

		bBlockMouseAim = true;

	}

	GetWorld()->GetTimerManager().ClearTimer(mResetGamepadAimTimer);
	GetWorld()->GetTimerManager().SetTimer(mResetGamepadAimTimer, this, &APlayerCharacter::ResetGamepadAimInput, 2.0f, false);
}

/*
* [Function] MoveCharacterByInput
* Description:
*   IAMoveTriggered 로부터 호출됩니다
*   플레이어를 Value 값에 기반하여 이동시킵니다.
*   Value 는 Vector2D 로 형변환 하여  X, 와 Y 축으로 재해석되며 이동 방향으로 출력됩니다
*/
void  APlayerCharacter::ResetGamepadAimInput()
{
	bBlockMouseAim = false;
}

/*
* [Function] UpdateRotationToMouseCursor
* Description:
*   마우스 커서위치로 케릭터를 향하게 해줍니다 (Yaw 회전만)
*   Tick 에서 이 함수를 호출하며  DeltaTime 을 이용하여 회전을 부드럽게 보간해줍니다
*/
void APlayerCharacter::UpdateRotationToMouseCursor(float DeltaTime)
{
	FHitResult HitResult;
	APlayerController* PC = Cast<APlayerController>(GetController());
	if(!bBlockMouseAim)
	{
	if (PC && PC->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
	{	
		FVector ActorLoc = GetActorLocation();
		ActorLoc.Z = 0.f;
		
		FVector	MouseLocation = HitResult.ImpactPoint;
		MouseLocation.Z = 0.f;
		
		FVector Dir = MouseLocation - ActorLoc;

		//목표 회전값 -> 그대로 넣으면 마우스를 향함
		FRotator TargetRot = Dir.Rotation();
		
		//Y로 정렬된 메쉬의 보정  Yaw 90도 불일치 해결
		FRotator AdjustedRot = TargetRot;
		AdjustedRot.Yaw -= 90.0f;

		//로테이션 부드럽게 보간하기 (RInterpTo)
		FRotator CurrentRot = GetMesh()->GetComponentRotation();
		FRotator SmoothRot = FMath::RInterpTo(CurrentRot, AdjustedRot, DeltaTime, 10.f);
		GetMesh()->SetWorldRotation(SmoothRot);

	}
	}
}

void APlayerCharacter::OnBaseSpeedChanged(const FOnAttributeChangeData& Data)
{
	GetCharacterMovement()->MaxWalkSpeed = mAttribute->GetBaseSpeed();
	//UE_LOG(LogTemp, Warning, TEXT("[0723] Walk Speed : %.2f"), GetCharacterMovement()->MaxWalkSpeed);
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	//오토스킬 클래스를 이 캐릭터 클래스에등록합니다.
	//스킬매니저에 의해 자동 트리거되는 스킬들을 GAS 하에서 캐스팅하는 어빌리티 클래스이므로 GAS 와 연계되는 게임 전반과 스킬 시스템이 상호작용하기 위한 중추입니다
	if (mASC)
		mASC->InitAbilityActorInfo(this, this); // 또는 PlayerState, Controller 등 적절한 Owner 설정
	
	//스킬매니저 초기화 -> 게임 시작 시 초기 세팅과 같은 셋업 행위를 합니다.
	if(mSkillManager)
		mSkillManager->InitializeDefaultSkills();

	//필요한 위젯클래스 들에 ASC 넘겨주고 델리게이트 바인딩 수행시키기
	if (UGameplayHUD* HUDWidget = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
	{
		HUDWidget->BindToAttribute(mASC);
	}

	// TODO(승학): 어트리뷰트에 임시 HP 설정. 1차 테스트 완료 후 반드시 삭제
	//바로 Setter 에 접근해서 설정하고자 한다면 
	// mAttribute->SetHP(100.0f);
	// GAS 가 권장하는 방식 
	FGameplayAttribute HPAttr = UPlayerAttributeSet::GetHPAttribute();
	FGameplayAttribute HPMaxAttr = UPlayerAttributeSet::GetHPMaxAttribute();
	
	mASC->SetNumericAttributeBase(HPMaxAttr, 150.0f);		//임시 HPMax 600 설정
	mASC->SetNumericAttributeBase(HPAttr, 150.0f);		//임시 HP 500 설정
	FGameplayAttribute LevelAttr = UPlayerAttributeSet::GetLevelAttribute();
	FGameplayAttribute CurExpAttr = UPlayerAttributeSet::GetExpCurrentAttribute();
	mASC->SetNumericAttributeBase(LevelAttr, 1.0f);		    //초기 레벨 설정 = 1
	mASC->SetNumericAttributeBase(CurExpAttr, 0.0f);		//레벨 당 시작 경험치  = 0

	mFollowingFloor->CreateDynamicMaterialInstance(0);
	FGameplayAttribute BaseSpeedAttr = UPlayerAttributeSet::GetBaseSpeedAttribute();
	mASC->SetNumericAttributeBase(BaseSpeedAttr, 500.0f);		    //Base Speed = 500
	GetCharacterMovement()->MaxWalkSpeed = mAttribute->GetBaseSpeed();

	mASC->GetGameplayAttributeValueChangeDelegate(mAttribute->GetBaseSpeedAttribute()).AddUObject(this, &APlayerCharacter::OnBaseSpeedChanged);


	mASC->AddLooseGameplayTag(FGameplayTag::RequestGameplayTag("System.Freezeable.Player"));

	// SystemFreeze Register
	mASC->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag("System.Freeze"), EGameplayTagEventType::NewOrRemoved)
		.AddUObject(this, &APlayerCharacter::OnFreezeTagChanged);


}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//케릭터의 메쉬를 마우스 커서로 향하게 회전시키는 함수 호출
	UpdateRotationToMouseCursor(DeltaTime);

	// 이동 관련 태그 부여
	if(mASC)
	{
		FGameplayTag	GroundMoveTag = TAG_STATE("Move.Ground");
		FGameplayTag	IdleGroundTag = TAG_STATE("Idle.Ground");

		if (GetCharacterMovement()->Velocity.Size() < 5.f && 
			GetCharacterMovement()->IsMovingOnGround())
		{
			// Move Ground 태그 제거
			mASC->RemoveLooseGameplayTag(GroundMoveTag);

			// Idle-Ground 태그 부여
			if (!mASC->HasMatchingGameplayTag(IdleGroundTag))
			mASC->AddLooseGameplayTag(IdleGroundTag);

			if (mAnimInst)
				mAnimInst->SetPlayerAnim(EPlayerAnim::IdleGround);
		}

		else if (GetCharacterMovement()->Velocity.Size() > 5.f &&
			GetCharacterMovement()->IsMovingOnGround())
		{
			// 지면에 있고 이동 중인 상태
			// Idle Ground 태그 제거
			mASC->RemoveLooseGameplayTag(IdleGroundTag);

			// Move Ground 태그 부여
			if (!mASC->HasMatchingGameplayTag(GroundMoveTag))
				mASC->AddLooseGameplayTag(GroundMoveTag);

			if (mAnimInst)
				mAnimInst->SetPlayerAnim(EPlayerAnim::MoveGround);
		}
	}
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


void APlayerCharacter::RefreshSkillCache()
{
	if (mSkillManager)
	{
		mSkillManager->CacheAllSkills();
		UE_LOG(LogTemp, Warning, TEXT("Skill cache refreshed!"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SkillManager not found"));
	}
}

void APlayerCharacter::AddSkillByTag(const FString& TagString)
{
	if (mSkillManager)
	{
		mSkillManager->AddSkillByTag(TagString);
		UE_LOG(LogTemp, Warning, TEXT("Skill cache refreshed!"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SkillManager not found"));
	}
}

void APlayerCharacter::ReplaceSkillByTag(int32 Index, const FString& TagString)
{
	const FGameplayTag SkillTag = FGameplayTag::RequestGameplayTag(*TagString);

	if (!mSkillManager)
	{
		UE_LOG(LogTemp, Error, TEXT("SkillManagerComponent not found"));
		return;
	}

	UPlayerSkillData* SkillData = mSkillManager->FindSkillInCache(SkillTag);
	if (!SkillData)
	{
		UE_LOG(LogTemp, Error, TEXT("Skill [%s] not found in cache"), *TagString);
		return;
	}

	if (mSkillManager->ReplaceSkill(Index, SkillData))
	{
		UE_LOG(LogTemp, Warning, TEXT("Skill [%d] replaced with [%s]"), Index, *SkillData->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Skill replacement failed"));
	}
}

void APlayerCharacter::RemoveSkillAt(int32 Index)
{
	if (!mSkillManager )
	{
		UE_LOG(LogTemp, Error, TEXT("SkillManagerComponent not found"));
		return;
	}

	if (Index < 0 || Index > 4)
	{
		UE_LOG(LogTemp, Error, TEXT("Outof Range  0 - 4"));
		return;
	}

	if (mSkillManager->RemoveSkill(Index))
	{
		UE_LOG(LogTemp, Warning, TEXT("Skill [%d] removed"), Index);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Skill remove failed"));
	}
}

void APlayerCharacter::StatMemoryPool()
{
	if (ACombatGameMode* GameModeHasPool = Cast<ACombatGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GameModeHasPool->GetProjectilePoolManager()->LogPoolStats();
	}
}

void APlayerCharacter::SetLevelTransition(float TransitionValue)
{
	// 발밑 스태틱 메시의 머티리얼 분기 처리 -> 이것만으로도 배경 이펙트 바뀜
	mFollowingFloor->SetScalarParameterValueOnMaterials(TEXT("LayerSelector"), TransitionValue);
}

void APlayerCharacter::SetAutoSpawnEnemy()
{
	//게임 인스턴스를 얻는다
	if (UCustomGameInstance* GameInst = Cast<UCustomGameInstance>(GetGameInstance()))
	{
		GameInst->bAutoSpawnEnemy = !GameInst->bAutoSpawnEnemy;
	}

}

void APlayerCharacter::PrintCharacterAttributes()
{
	UE_LOG(LogTemp, Warning, TEXT("APlayerCharacter :: HP[%.0f]/[%.0f] | WalkSpeed[%.2f]"), mAttribute->GetHP(), mAttribute->GetHPMax(), mAttribute->GetBaseSpeed());
}

void APlayerCharacter::DebugSkillUpgrade(const FString& SkillTagString, int32 UpgradeEnumIndex)
{
#if WITH_EDITOR
	if (UpgradeEnumIndex < 0 || UpgradeEnumIndex > 5)
		return;

	const FGameplayTag SkillTag = FGameplayTag::RequestGameplayTag(*SkillTagString);
	
	ESkillUpgradeType	UpgradeType = static_cast<ESkillUpgradeType>(UpgradeEnumIndex);

	FSkillUpgradeOption UpgradeOption;

	FString	OutText = FString::Printf(TEXT("테스트용 업그레이드: 대상 스킬 태그 [%s]"), *SkillTagString);
	UpgradeOption.Description = FText::FromString(OutText);

	OutText = FString::Printf(TEXT("디버깅용 업그레이드"));
	UpgradeOption.DisplayName = FText::FromString(OutText);

	UpgradeOption.TargetSkillTag = SkillTag;

	UpgradeOption.UpgradeType = UpgradeType;

	UpgradeOption.Value = 1.0f;

	if (mASC)
	{
		mSkillManager->ApplyUpgrade(UpgradeOption);
	}
#endif
}

void APlayerCharacter::DebugGenerateUpgrade(int32 UpgradeSelectionCount)
{
#if WITH_EDITOR
	if (UpgradeSelectionCount != 3)
		return;

	if (!mSkillManager)
		return;

		// 업그레이드 선택지 3개 만들기
		TArray<FSkillUpgradeOption> GeneratedUpgradeSelections = mSkillManager->CreateUpgradeOptions(UpgradeSelectionCount);

	// 만든 업그레이드 선택지를 UI 로 출력하라고 보내기
	// UI -> ShowRewardSelection (GeneratedLevelupRewards)
	if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
	{
		// 0.8f 지연 호출
		FTimerHandle	DelayedUpgradePanelHandle;
		FTimerDelegate		TimerCallBack;
		TimerCallBack.BindLambda([HUD, GeneratedUpgradeSelections]()
			{
				HUD->LaunchSkillUpgradePanel(GeneratedUpgradeSelections);
			});

		GetWorld()->GetTimerManager().SetTimer(DelayedUpgradePanelHandle, TimerCallBack, 0.8f, false);
	}

#endif
}