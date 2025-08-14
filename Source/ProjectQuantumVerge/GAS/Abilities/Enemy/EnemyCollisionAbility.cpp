// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCollisionAbility.h"
#include "GAS/Effects/Damage/GameplayEffectDamagePhysical.h"

UEnemyCollisionAbility::UEnemyCollisionAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	//InstancingPolicy = EGameplayAbilityInstancingPolicy::NonInstanced;

	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = FGameplayTag::RequestGameplayTag(TEXT("Skill.EnemyCollision"));
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);

	//UE_LOG(LogTemp, Error, TEXT("[EnemyCollisionAbility] Constructor Called"));
}

void UEnemyCollisionAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	//UE_LOG(LogTemp, Error, TEXT("[UEnemyCollisionAbility] ActivateAbility Called"));

	if (!TriggerEventData || TriggerEventData->TargetData.Num() == 0)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}

	FGameplayAbilityTargetData_SingleTargetHit* HitData = static_cast<FGameplayAbilityTargetData_SingleTargetHit*>(TriggerEventData->TargetData.Data[0].Get());
	if (!HitData)
	{
		//UE_LOG(LogTemp, Warning, TEXT("[EnemyCollisionAbility] HitData is Null"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
	}

	//이 어빌리티를 발생시킨 Actor(EnemyBase)의 ASC를 얻어온다.
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	//Target의 ASC를 얻어온다.
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitData->HitResult.GetActor());

	//데미지를 주기 위해 Physical GameplayEffect를 생성 및 동작한다. //ActorInfo 여기서는 Enemy(Ability 발생시킨 객체)
	FGameplayEffectContextHandle Context = MakeEffectContext(Handle, ActorInfo);

	//HitResult 정보를 넘겨준다
	//Context.AddHitResult(HitData->HitResult);

	//GameplayEffectPhysical 생성
	// parameter : level - 원본 데이터의 몇배 적용할지
	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(UGameplayEffectDamagePhysical::StaticClass(), 1.0f);

	SpecHandle.Data->SetContext(Context);

	//각각의 ASC로부터 원하는 Attribute를 얻어온다.
	float Damage = SourceASC->GetSet<UBaseAttributeSet>()->GetBaseDamage();

	//EffectPhysical 클래스에서 지정한 SetByCaller에 Damage 값을 넘겨준다.
	SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(TEXT("Data.Damage")), 
		-Damage);

	TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
