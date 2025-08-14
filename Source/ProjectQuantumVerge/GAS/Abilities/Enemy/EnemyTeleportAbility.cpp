// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyTeleportAbility.h"
#include "Effects/Damage/GameplayEffectDamagePhysical.h"

UEnemyTeleportAbility::UEnemyTeleportAbility()
{
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DecalMtrlAsset(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/DCteleportIndicator_Inst.DCTeleportIndicator_Inst'"));
	if (DecalMtrlAsset.Succeeded())
	{
		mTeleportIndicateDecal = DecalMtrlAsset.Object;
	}

	mTeleportNiaSys = TSoftObjectPtr<UNiagaraSystem>(FSoftObjectPath(TEXT("/Script/Niagara.NiagaraSystem'/Game/Vefects/Easy_Shockwaves_VFX/VFX/Shockwaves/Particles/Color_Variation/VFX_Shockwave_01_Purple_1s.VFX_Shockwave_01_Purple_1s'")));
	mTeleportSound = TSoftObjectPtr<USoundBase>(FSoftObjectPath(TEXT("/Script/Engine.SoundWave'/Engine/EditorSounds/GamePreview/PossessPlayer.PossessPlayer'")));
}

void UEnemyTeleportAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	UE_LOG(LogTemp, Warning, TEXT("[UEnemyTeleportAbility] ActivateAbility Called"));

	mOwnerEnemy->mAbilities.Add(this);

	ShowTeleportIndicator();
}

void UEnemyTeleportAbility::Release()
{
	if (mSpawnedDecal)
	{
		mSpawnedDecal->DestroyComponent();
		mSpawnedDecal = nullptr;
	}


	Super::Release();
}

void UEnemyTeleportAbility::ShowTeleportIndicator()
{
	UE_LOG(LogTemp, Warning, TEXT("[UEnemyTeleportAbility] ShowTeleportIndicator Called"));

	APlayerCharacter* PC = mOwnerEnemy->GetTarget();
	if (!PC)
		return;

	int32 PosX = FMath::RandRange(-400, 400) + 400;
	int32 PosY = FMath::RandRange(-400, 400) + 400;

	mTargetLocation = PC->GetActorLocation() + FVector(PosX, PosY, 0);

	//mSpawnedDecal = UGameplayStatics::SpawnDecalAttached(mTeleportIndicateDecal, FVector(mAttackRange), mOwnerEnemy->GetRootComponent(), NAME_None, mTargetLocation, FRotator(-90, 0, 0), EAttachLocation::KeepWorldPosition);

	mSpawnedDecal = UGameplayStatics::SpawnDecalAtLocation(
		GetWorld(),
		mTeleportIndicateDecal,
		FVector(mAttackRange),
		mTargetLocation,
		FRotator(-90, 0, 0)
	);

	mCooldown = 5.0f;
	UE_LOG(LogTemp, Warning, TEXT("[UEnemyTeleportAbility] mCooldown : %.2f"), mCooldown);

	GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemyTeleportAbility::ExecuteTeleport, mCooldown);
}

void UEnemyTeleportAbility::ExecuteTeleport()
{
	UE_LOG(LogTemp, Warning, TEXT("[UEnemyTeleportAbility] ExecuteTeleport Called"));

	if (mSpawnedDecal)
	{
		mSpawnedDecal->DestroyComponent();
		mSpawnedDecal = nullptr;
	}

	if (!mOwnerEnemy->GetAbilitySystemComponent()->HasMatchingGameplayTag(TAG_FREEZE) &&
		!mOwnerEnemy->GetAbilitySystemComponent()->HasMatchingGameplayTag(TAG_STATE("Stunned"))
		)
	{
		mOwnerEnemy->SetActorLocation(mTargetLocation);
		TeleportAttack();
	}

	//Ability 종료
	Release();
}

void UEnemyTeleportAbility::TeleportAttack()
{
	//Player Detect Success
	if (DetectPlayerByOverlap(mTargetLocation, mAttackRange))
	{
		// BaseDamage 어트리뷰트 타입 정보를 담은 키 생성
		FGameplayAttribute BaseDamageAttr = UEnemyAttributeSet::GetBaseDamageAttribute();
		float Damage = mOwnerEnemy->GetAbilitySystemComponent()->GetNumericAttribute(BaseDamageAttr);
		UGameplayEffectLibrary::ApplyDamageEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), UGameplayEffectDamagePhysical::StaticClass(), Damage);
	}

	UFXManagerSubsystem* FXManager = mOwnerEnemy->GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
	FXManager->SpawnNiagaraAtLocation(mOwnerEnemy.Get(), TEXT("TeleportEffect"), mTeleportNiaSys, mTargetLocation, FVector::OneVector, 3.0f);
	FXManager->PlaySFXAtLocation(GetWorld(), mTeleportSound, mTargetLocation);
}
