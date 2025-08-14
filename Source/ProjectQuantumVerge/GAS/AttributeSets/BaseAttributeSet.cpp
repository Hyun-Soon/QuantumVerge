// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAttributeSet.h"
#include "EnemyBase.h"
#include "PlayerCharacter.h"

void UBaseAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    //코드 최적화
    if (Data.EvaluatedData.Attribute == GetHPAttribute())
    {
        // Author : 승학
        // HP 를 0과 최대 HP 를 넘지 않도록 보정함
        ClampHP();

        // Author : 승학  
        // HP 위젯 업데이트 (메모리 풀링방식)
        UpdateHPBar(GetOwningActor());

        //if (HP.GetCurrentValue() <= 0.f)
        //{
        //    HandleDeath(GetOwningActor());
        //}
    }
    
    // Author : 승학
    // FCT 위젯 업데이트 (메모리 풀링방식)  --> 상태이상 또는 데미지 모두 검출하여 띄움
    UpdateFCTWidget(Data, GetOwningActor());

    
    // 인자 Data 의 유용한 사용 법
    
    // 1. Data 로 부터 소스정보를 얻어온다
    const FGameplayEffectSpec& Spec = Data.EffectSpec;

    // 2. Data 로 부터 
    // AggregatedTags 는 ActorTags 와 SpecTags 를 합친 것입니다
    // 계산 시점에서 최종적으로 사용되는 태그입니다
    const FGameplayTagContainer* AggregatedTags = Spec.CapturedSourceTags.GetAggregatedTags();

    // 소스 또는 타겟 Actor 가 가지고 있는 태그입니다
    // GameplayEffectSpec 생성 시점에 ASC 에서 가져오는 태그들입니다
    const FGameplayTagContainer& ActorTags = Spec.CapturedSourceTags.GetActorTags();

    // Ability 나 EffectSpec 에서 직접 설정한 태그들입니다.
    // Ability 실행 시점에 수동으로 추가가능한 태그들입니다 
    const FGameplayTagContainer& SpecTags = Spec.CapturedSourceTags.GetSpecTags();

    //  AssetTags 
    // 
    // 전달된 GE 가 어떤 성격을 가지고 있는지 표현하는 태그입니다
    // 이펙트가 전달될 때 설정한 이 형식의 태그를 다 가져옵니다
    // 우리 태그 규칙에서는 Effect 로 시작합니다 
    // ( 나 이런 성격의 이펙트야! 라는 의미입니다)
    // 예를 들어 ) Effect.Damage.Physical --->  나 물리 데미지 주는 이펙트야!  
    FGameplayTagContainer AssetTags;
    Spec.GetAllAssetTags(AssetTags);

    //GrantedTags
    // 
    // 이펙트가 적용된 대상에 부여되는 태그들입니다.
    // 설정 위치는 InheritableOwnedTagsContainer 에서 확인할 수 있습니다.
    // 우리 규칙에서는 State, Buff, Debuff 등으로 시작합니다
    // 예를 들어 State.Dead ---> 대상은 이제 죽었음! 입니다 
    FGameplayTagContainer GrantedTags;
    Spec.GetAllGrantedTags(GrantedTags);

    //BlocktedAbilityTags
    // 
    // GE 가 적용 될 때 어떤 어빌리티가 차단되는지 결정하는 태그들입니다
    // 예를들어 특정 능력 사용금지  Ability.Move 라고 하면 해당 태그의 어빌리티가 차단됩니다.
    // 설정 위치는 GE에셋 에서 GameplayEffect.BlockedAbilityTags 입니다
    FGameplayTagContainer BlockedAbilityTags;
    Spec.GetAllBlockedAbilityTags(BlockedAbilityTags);

}


void UBaseAttributeSet::ClampHP()
{
    float NewHP = FMath::Clamp(HP.GetCurrentValue(), 0.f, HPMax.GetCurrentValue());
    HP.SetCurrentValue(NewHP);
    //UE_LOG(LogTemp, Warning, TEXT("Current HP Clamped!"));
    //UE_LOG(LogTemp, Warning, TEXT("Owner : [%s]  Value from direct :: %.f / %.f"),*GetOwningActor()->GetName(), HP.GetBaseValue(), HP.GetCurrentValue());   
}

// NOTE(승학) 
// 지속형 이펙트는 여길 안들어와서 그냥 델리게이트로 역할 다시 넘겼습니다
//void UBaseAttributeSet::HandleDeath(AActor* OwnerActor)
//{
//    if (!OwnerActor)
//        return;
//
//    if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerActor))
//    {
//        ASC->AddLooseGameplayTag(TAG_STATE("Dead"));
//    }
//}

void UBaseAttributeSet::UpdateHPBar(AActor* OwnerActor)
{
    if (AEnemyBase* EnemyActor = Cast<AEnemyBase>(OwnerActor))
    {
        // 에너미의 HP 바 업데이트
		EnemyActor->ActivateOrUpdateHPBar(HP.GetCurrentValue(), HPMax.GetCurrentValue());
    }
    else if (APlayerCharacter* PlayerActor = Cast<APlayerCharacter>(OwnerActor))
    {
        // 플레이어의 HP 바 업데이트
    }
}

void UBaseAttributeSet::UpdateFCTWidget(const FGameplayEffectModCallbackData& Data, AActor* OwnerActor)
{
    // Data 로 부터 소스정보를 얻어온다
    const FGameplayEffectSpec& Spec = Data.EffectSpec;

    // 대상에 Granted 된 Tags 들을 가져온다  --> 상태이상 체크
    FGameplayTagContainer GrantedTags;
    Spec.GetAllGrantedTags(GrantedTags);

    // 이펙트에 포함된 에셋 태그를 다 가져온다  -->  데미지 타입 체크
    FGameplayTagContainer AssetTags;
    Spec.GetAllAssetTags(AssetTags);

    // 출력할 색상
    FLinearColor FCTColor;

    //UE_LOG(LogTemp, Warning, TEXT("AssetTags count: %d"), AssetTags.Num());
    
    // 1. 데미지인지 체크   --> AssetTags  
    //      에서 Damage.  가 있는지 검출  -> 있으면 색상 구하고 데미지 텍스트 생성
    for (const FGameplayTag& Tag : AssetTags)
    {
        if (Tag.RequestDirectParent() == TAG_DAMAGE(""))
        {
            FCTColor = FCombatTextUtility::ConvertStateTagToLinearColor(Tag);

            const FGameplayModifierEvaluatedData& EvalData = Data.EvaluatedData;
            // 데미지 검출
            float Damage = EvalData.Magnitude;

            if (AEnemyBase* EnemyActor = Cast<AEnemyBase>(OwnerActor))
            {
                // 에너미의 FCT 위젯 업데이트
                EnemyActor->ActivateOrUpdateFCTWidget(FMath::Abs(Damage), FCTColor);
            }
            //else if (APlayerCharacter* PlayerActor = Cast<APlayerCharacter>(OwnerActor))
            //{
            //    // 플레이어가 피해 받았을 때라면 -> 플레이어는 아직 데미지 텍스트 기획 의도 없음
            //}

            break;
        }
    }

    // 2. 상태이상 체크      -->  GrantedTags
    //      에서 State.  가 있는지 검출  -> 있으면 색상 구하고 데미지 텍스트 생성
    for (const FGameplayTag& Tag : GrantedTags)
    {
        
        if (Tag.RequestDirectParent() == TAG_STATE(""))// State 태그인지 확인
        {
            // State 태그를 문자열로 컨버트
            FString Message = FCombatTextUtility::ConvertStateTagToMessage(Tag);
            
            FCTColor = FCombatTextUtility::ConvertStateTagToLinearColor(Tag);

            if (!Message.IsEmpty())
            {
                // 타깃 엑터를 참조하여 이 상태메시지를 FCT 로 생성호출
                if (AEnemyBase* EnemyActor = Cast<AEnemyBase>(OwnerActor))
                {

                    EnemyActor->ActivateOrUpdateFCTWidget(Message, FCTColor);
                }
            }
            else
            {
                // 타깃이 없을 경우 기본 처리

            }

        }
    }
}