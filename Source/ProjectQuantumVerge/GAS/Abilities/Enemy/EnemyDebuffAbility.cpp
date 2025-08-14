// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyDebuffAbility.h"
#include "EnemyBase.h"
#include "GameplayEffectDebuffSlowInstant.h"

UEnemyDebuffAbility::UEnemyDebuffAbility()
{
}

void UEnemyDebuffAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mDebuff = UGameplayEffectDebuffSlowInstant::StaticClass(); //Temp

	CastDebuff();

	Release();
	//GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemyDebuffAbility::CastDebuff, 5.0f, true);
}

void UEnemyDebuffAbility::CastDebuff()
{
	//UE_LOG(LogTemp, Warning, TEXT("[0723] CastDebuff() Called. DebuffName : %s"), *(mDebuff.GetDefaultObject()->GetName()));

	APlayerCharacter* PC = mOwnerEnemy->GetTarget();
	if (!PC)
		return;

	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	const UEnemyAttributeSet* EAS = Cast<UEnemyAttributeSet>(mOwnerEnemy->GetAbilitySystemComponent()->GetAttributeSet(UEnemyAttributeSet::StaticClass()));
	float SkillCoef = EAS->GetSkillCoef();

	UGameplayEffectLibrary::ApplyDebuffEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), mDebuff, mCooldown, SkillCoef, 300.0f); //TODO(현순) :: DT 연동
}

void UEnemyDebuffAbility::Release()
{
	Super::Release();
}



