// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySlowAuraAbility.h"
#include "EnemyBase.h"
#include "Effects/Debuff/GameplayEffectDebuffSlowDuration.h"
#include "GAS/AttributeSets/PlayerAttributeSet.h"

UEnemySlowAuraAbility::UEnemySlowAuraAbility()
{

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DecalMtrlAsset(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/M_Ripple_Distortion_Inst.M_Ripple_Distortion_Inst'"));
	if (DecalMtrlAsset.Succeeded())
		mAuraDecalMat = DecalMtrlAsset.Object;

	//static ConstructorHelpers::FObjectFinder<UMaterialInterface> DecalMatAsset(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/DCSlowAura_Inst.DCSlowAura_Inst'"));
	//if (DecalMatAsset.Succeeded())
	//	mAuraDecalMat = DecalMatAsset.Object;

	//if (!mSlowAuraSystem)
	//{
	//	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> AuraSystemFinder(TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/FreeNiagaraPack/Effects/NS_StarTrack_Medium.NS_StarTrack_Medium'"));
	//	if (AuraSystemFinder.Succeeded())
	//	{
	//		mSlowAuraSystem = AuraSystemFinder.Object;
	//	}
	//}
}

void UEnemySlowAuraAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mOwnerEnemy.Get()->mAbilities.Add(this);

	// 1. MID 생성
	mAuraDecalMID = UMaterialInstanceDynamic::Create(mAuraDecalMat, mOwnerEnemy.Get());

	// 2. Decal 생성 및 적용
	mAuraDecalComp = UGameplayStatics::SpawnDecalAttached(
		mAuraDecalMID,
		FVector(mAttackRange), // 크기는 의미 없음. Radius로 표현
		mOwnerEnemy->GetRootComponent(),
		NAME_None,
		FVector::ZeroVector,
		FRotator(-90, 0, 0),
		EAttachLocation::KeepRelativeOffset,
		0.0f
	);

	if (mAuraDecalMID)
		mAuraDecalMID->SetVectorParameterValue(TEXT("EmissiveColor"), mOwnerEnemy->GetColorTheme());

	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	UGameplayStatics::SpawnDecalAttached(
		mAuraDecalMat,
		FVector(mAttackRange),
		mOwnerEnemy->GetRootComponent(),
		NAME_None,
		FVector::ZeroVector,
		FRotator(-90, 0, 0),
		EAttachLocation::KeepRelativeOffset,
		0.0f
	);

	GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemySlowAuraAbility::TickAura, 0.2f, true);
}

void UEnemySlowAuraAbility::TickAura()
{
	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	if (DetectPlayerByOverlap(mOwnerEnemy->GetActorLocation(), mAttackRange))
	{
		//UE_LOG(LogTemp, Warning, TEXT("[0722] SlowAura Detected Player!!!"));
		
		UGameplayEffectLibrary::ApplyDebuffEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), UGameplayEffectDebuffSlowDuration::StaticClass(), mCooldown, mSkillCoef);

		//UE_LOG(LogTemp, Error, TEXT("[0721] BaseSpeed after Apply: %f"), TargetASC->GetNumericAttribute(UPlayerAttributeSet::GetBaseSpeedAttribute()));

		//debug
		//FGameplayTagContainer GrantedTagContainer;
		//Spec.Data.Get()->GetAllGrantedTags(GrantedTagContainer);
		//for (auto& Tag : GrantedTagContainer)
		//{
		//	UE_LOG(LogTemp, Warning, TEXT("[0721] GrantedTag : %s"), *Tag.ToString());
		//}
	}
}

void UEnemySlowAuraAbility::Release()
{
	Super::Release();
}