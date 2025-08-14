// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Effects/GameplayEffectLibrary.h"

void UGameplayEffectLibrary::ApplyDebuffEffect(
	AActor* SourceActor,
	AActor* TargetActor,
	TSubclassOf<UGameplayEffect> DebuffEffectClass,
	float Duration,
	float Ratio,
	float Damage)
{
	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

	if (SourceASC && TargetASC && DebuffEffectClass)
	{
		FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
		EffectContext.AddSourceObject(SourceActor);

		FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DebuffEffectClass, 1.0f, EffectContext);
		if (SpecHandle.IsValid())
		{
			//NOTE(현순) :: GE에서 해당 태그를 가진 SetByCaller가 없어면 알아서 무시됨.
			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Duration"), Duration);
			/*float DebugDuration = SpecHandle.Data->GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Duration"), true, -999.f);
			UE_LOG(LogTemp, Warning, TEXT("[0723] ApplyDebuffEffect Duration : %.2f"), DebugDuration);*/

			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Ratio"), Ratio);
			/*float DebugRatio = SpecHandle.Data->GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.SlowRatio"), true, -999.f);
			UE_LOG(LogTemp, Warning, TEXT("[0723] ApplyDebuffEffect SlowRatio : %.2f"), DebugRatio);*/

			
			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Damage"), Damage);
			/*float DebugDamage = SpecHandle.Data->GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Damage"), true, -999.f);
			UE_LOG(LogTemp, Warning, TEXT("[0723] ApplyDebuffEffect Damage : %.2f"), DebugDamage);*/

			TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}

void UGameplayEffectLibrary::ApplyDamageEffect(AActor* SourceActor, AActor* TargetActor, TSubclassOf<UGameplayEffect> DamageEffectClass, float DamageAmount)
{

	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

	if (SourceASC && TargetASC && DamageEffectClass)
	{
		FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
		EffectContext.AddSourceObject(SourceActor);

		FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, EffectContext);
		if (SpecHandle.IsValid())
		{
			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), DamageAmount);
			TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}

void UGameplayEffectLibrary::ApplyRecoverEffect(AActor* SourceActor, AActor* TargetActor, TSubclassOf<UGameplayEffect> DebuffEffectClass, float Duration, float Ratio, float Damage)
{
	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor);
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);

	if (SourceASC && TargetASC && DebuffEffectClass)
	{
		FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
		EffectContext.AddSourceObject(SourceActor);

		FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DebuffEffectClass, 1.0f, EffectContext);
		if (SpecHandle.IsValid())
		{
			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Ratio"), 1 / Ratio);
			/*float DebugRatio = SpecHandle.Data->GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.SlowRatio"), true, -999.f);
			//UE_LOG(LogTemp, Warning, TEXT("[0723] ApplyRecoverEffect SlowRatio : %.2f"), DebugRatio);*/


			SpecHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Damage"), -Damage);
			/*float DebugDamage = SpecHandle.Data->GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.Damage"), true, -999.f);
			//UE_LOG(LogTemp, Warning, TEXT("[0723] ApplyRecoverEffect Damage : %.2f"), DebugDamage);*/

			TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}



