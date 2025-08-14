// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAbilityBase.h"
#include "EnemyBase.h"

UEnemyAbilityBase::UEnemyAbilityBase()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UEnemyAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mOwnerEnemy = Cast<AEnemyBase>(ActorInfo->OwnerActor);
	if (!mOwnerEnemy.IsValid())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	ActivationBlockedTags.AddTag(TAG_FREEZE);
	ActivationBlockedTags.AddTag(TAG_STATE("Stunned"));
	ActivationBlockedTags.AddTag(TAG_STATE("Confused"));

	// Cooldown 어트리뷰트 타입 정보를 담은 키 생성
	FGameplayAttribute CooldownAttr = UEnemyAttributeSet::GetCooldownAttribute();
	mCooldown = mOwnerEnemy->GetAbilitySystemComponent()->GetNumericAttribute(CooldownAttr);

	// SkillCoef 어트리뷰트 타입 정보를 담은 키 생성
	FGameplayAttribute SkillCoefAttr = UEnemyAttributeSet::GetSkillCoefAttribute();
	mSkillCoef = mOwnerEnemy->GetAbilitySystemComponent()->GetNumericAttribute(SkillCoefAttr);

	// AttackRange 어트리뷰트 타입 정보를 담은 키 생성
	FGameplayAttribute AttackRangeAttr = UEnemyAttributeSet::GetAttackRangeAttribute();
	mAttackRange = mOwnerEnemy->GetAbilitySystemComponent()->GetNumericAttribute(AttackRangeAttr);

	mAbilityData = { Handle, ActorInfo, ActivationInfo };
}

bool UEnemyAbilityBase::DetectPlayerByOverlap(FVector DetectLocation, float DetectRange)
{
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(mOwnerEnemy.Get());

	TArray<FOverlapResult> Results;
	GetWorld()->OverlapMultiByChannel(
		Results,
		DetectLocation,
		FQuat::Identity,
		EnemySkillChannel,
		FCollisionShape::MakeSphere(DetectRange),
		QueryParams
	);

	bool DetectResult = static_cast<bool>(Results.Num());

	return DetectResult;
}

//자식 리소스 정리 후, 호출
void UEnemyAbilityBase::Release()
{
	FTimerManager& TimeManager = GetWorld()->GetTimerManager();

	//Timer Clear
	TimeManager.ClearTimer(mTimerHandle);

	EndAbility(mAbilityData.CachedHandle, mAbilityData.CachedActorInfo, mAbilityData.CachedActivationInfo, true, false);
}

//GEConstants : Level 진행에 따라 Curve를 사용해, 적용할 값을 산출하는 데 이용된다. 현재 SetByCaller 방식을 사용하고 있으므로 별 의미 없음.
