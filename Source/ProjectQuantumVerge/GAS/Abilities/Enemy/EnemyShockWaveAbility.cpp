// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyShockWaveAbility.h"
#include "EnemyBase.h"
#include "GameplayEffectDamagePhysical.h"
#include "PlayerAttributeSet.h"
#include "CustomGameInstance.h"
#include "FXManagerSubsystem.h"

UEnemyShockWaveAbility::UEnemyShockWaveAbility()
{
	//static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraSys(TEXT("/Script/Niagara.NiagaraSystem'/Game/Vefects/Easy_Shockwaves_VFX/VFX/Shockwaves/Particles/Color_Variation/VFX_Shockwave_01_Black_Big_1s.VFX_Shockwave_01_Black_Big_1s'"));
	//if (NiagaraSys.Succeeded())
	//	mShockWaveNiaSys = NiagaraSys.Object;
}

void UEnemyShockWaveAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UE_LOG(LogTemp, Warning, TEXT("[UEnemyShockWaveAbility] ActivateAbility Called"));

	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	//// 1. MID 생성
	//mAuraDecalMID = UMaterialInstanceDynamic::Create(mAuraDecalMat, mOwnerEnemy.Get());

	//// 2. Decal 생성 및 적용
	//mWaveDecal = UGameplayStatics::SpawnDecalAttached(
	//	mAuraDecalMID,
	//	FVector(mAttackRange), // 크기는 의미 없음. Radius로 표현
	//	mOwnerEnemy->GetRootComponent(),
	//	NAME_None,
	//	FVector::ZeroVector,
	//	FRotator(-90, 0, 0),
	//	EAttachLocation::KeepRelativeOffset,
	//	0.0f
	//);

	//Cooldown > Wave시간 보장
	if (mCooldown <= (mAttackRange / mWaveSpeed))
	{
		mWaveSpeed = mAttackRange / mCooldown - 0.1f;
	}

	mShockWaveNiaSys = TSoftObjectPtr<UNiagaraSystem>(FSoftObjectPath(TEXT("/Script/Niagara.NiagaraSystem'/Game/Vefects/Easy_Shockwaves_VFX/VFX/Shockwaves/Particles/Color_Variation/VFX_Shockwave_01_Black_Big_1s.VFX_Shockwave_01_Black_Big_1s'")));
	mShockWaveSound = TSoftObjectPtr<UNiagaraSystem>(FSoftObjectPath(TEXT("/Script/Engine.SoundWave'/Game/VFX/Vefects/Easy_Shockwaves_VFX/Audio/Waves/SFX_Vefects_Shockwave_05_1s.SFX_Vefects_Shockwave_05_1s'")));

	//1. overlap 범위가 점점 커져야 함.
	//2. overlap에서 player 감지 시, SphereRadius는 계속 커지면서 decal 그려야 하지만 overlap 더이상 수행 X
	//3. cooldown마다 ShockWave 시행
	ShockWave();

	Release();

	//GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemyShockWaveAbility::ShockWave, mCooldown, true);
}

void UEnemyShockWaveAbility::ShockWave()
{
	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	UFXManagerSubsystem* FXManager = GetWorld()->GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	if (!FXManager)
		return;

	FXManager->SpawnNiagaraAtLocation(mOwnerEnemy.Get(), TEXT("ShockWave"), mShockWaveNiaSys, mOwnerEnemy->GetActorLocation());
	FXManager->PlaySFXAtLocation(mOwnerEnemy.Get(), mShockWaveSound, mOwnerEnemy->GetActorLocation());

	//GetWorld()->GetTimerManager().SetTimerForNextTick([this, FXManager]()
	//	{
	//		FXManager->SpawnNiagaraAtLocation(mOwnerEnemy.Get(), TEXT("ShockWave"), mShockWaveNiaSys, mOwnerEnemy->GetActorLocation());
	//		FXManager->PlaySFXAtLocation(mOwnerEnemy.Get(), TEXT("ShockWave"), mShockWaveSound, mOwnerEnemy->GetActorLocation());
	//	});

	ExpandWave();
	//GetWorld()->GetTimerManager().SetTimer(mWaveExpandTimerHandle, this, &UEnemyShockWaveAbility::ExpandWave, mWaveDt, true);
}

void UEnemyShockWaveAbility::ExpandWave()
{
	if (CVarDebugLines.GetValueOnGameThread() == 1) // 값이 1이면 디버그 출력
	{
		DrawDebugSphere(GetWorld(), mOwnerEnemy->GetActorLocation(), mWaveRadius, 10, FColor::Red, false, 0.1f);
	}

	if (mWaveRadius >= mAttackRange)
	{
		bHitPlayer = false;
		mWaveRadius = 0.0f;
		GetWorld()->GetTimerManager().ClearTimer(mWaveExpandTimerHandle);
		return;
	}

	if (!bHitPlayer && DetectPlayerByOverlap(mOwnerEnemy->GetActorLocation(), mWaveRadius))
	{
		bHitPlayer = true;
		UGameplayEffectLibrary::ApplyDamageEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), UGameplayEffectDamagePhysical::StaticClass(), -1000.0); //MagicNumer
	}

	mWaveRadius += mWaveSpeed * mWaveDt;
	if (mAuraDecalMID)
		mAuraDecalMID->SetScalarParameterValue(TEXT("Radius"), mWaveRadius);
}

void UEnemyShockWaveAbility::Release()
{
	//GetWorld()->GetTimerManager().ClearTimer(mWaveExpandTimerHandle);

	Super::Release();
}

