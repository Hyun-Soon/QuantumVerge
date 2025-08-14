// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayEffectBase.h"

void UGameplayEffectBase::OnApplied(FActiveGameplayEffectsContainer& ActiveGEContainer, FGameplayEffectSpec& GESpec, FPredictionKey& PredictionKey) const
{

	// 태그 분석해서 전투메시지 만들기 
    FGameplayTagContainer   AllGrantedTags;
    GESpec.GetAllGrantedTags(AllGrantedTags);

    for (const FGameplayTag& Tag : AllGrantedTags)
    {
        if (Tag.MatchesTag(TAG_STATE(""))) // State 태그인지 확인
        {
            FString Message = FCombatTextUtility::ConvertStateTagToMessage(Tag);
            if (!Message.IsEmpty())
            {
                // 💡 타깃 액터 가져오기
                TArray<TWeakObjectPtr<AActor>> TargetActors = GESpec.GetContext().GetActors();
                if (TargetActors.Num() > 0 && TargetActors[0].IsValid())
                {
                    AActor* TargetActor = TargetActors[0].Get();

                    // 🎯 메시지 + 타깃 액터를 컴뱃 텍스트에 출력
                    ShowFloatingCombatText(Message, TargetActor);
                }
                else
                {
                    // 타깃이 없을 경우 기본 처리
                    
                }

            }
        }
    }

}

void UGameplayEffectBase::ShowFloatingCombatText(const FString& CombatText, AActor* TargetActor) const
{

}
