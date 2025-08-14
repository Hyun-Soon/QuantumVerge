// Fill out your copyright notice in the Description page of Project Settings.

#include "SkillManagerComponent.h"
#include "PlayerCharacter.h"
#include "PlayerAutoSkill.h"
#include "ProjectileTest.h"

#include "GameplayEffectDamagePhysical.h"
#include "GameplayEffectUpgradeSkill.h"

#include "GameplayHUD.h"
#include "WidgetManager.h"

#include "CustomGameInstance.h"
#include "FXManagerSubsystem.h"
#include "CombatStatsSubsystem.h"

#include "LevelTransitionManager.h"

USkillManagerComponent::USkillManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    // 스킬 데이터테이블  로드 (스킬 데이터에셋들의 묶음 테이블임)
    static ConstructorHelpers::FObjectFinder<UDataTable>    SkillDT(TEXT("/Script/Engine.DataTable'/Game/Blueprint/SkillData/DTPlayerSkillRow.DTPlayerSkillRow'"));
    if (SkillDT.Succeeded())
        mSkillDataTable = SkillDT.Object;

    CacheAllSkills();
    
    // DB 에서 기본스킬 로드
    FSkillDataRow* DefaultSkill = mSkillDataTable->FindRow<FSkillDataRow>(FName(TEXT("Default")),TEXT("LookupPlayerDefaultSkill"));
    if (DefaultSkill)
        mDefaultSkill = DefaultSkill->SkillAsset.Get();

    // 업그레이드 스킬 이펙트의 BP 클래스 지정
    static ConstructorHelpers::FClassFinder<UGameplayEffect> UpgradeSkillEffectClass(TEXT("/Script/Engine.Blueprint'/Game/Blueprint/GAS/Effects/GE_UpgradeSkill.GE_UpgradeSkill_C'"));
    if (UpgradeSkillEffectClass.Succeeded())
        mUpgradeSkillEffectClass = UpgradeSkillEffectClass.Class;

}

void USkillManagerComponent::BeginPlay()
{
    Super::BeginPlay();

    //Sound Class 세팅
    UFXManagerSubsystem* FXManager = GetOwner()->GetGameInstance()->GetSubsystem<UFXManagerSubsystem>();
    if (FXManager)
    {
        USoundClass* SFXClass = FXManager->GetSFXClass();
        if (mDefaultSkill)
        {
            if (mDefaultSkill->ProjectileFireSound)
                mDefaultSkill->ProjectileFireSound->SoundClassObject = SFXClass;
            if (mDefaultSkill->ProjectileHitSound)
                mDefaultSkill->ProjectileHitSound->SoundClassObject = SFXClass;
        }

        TArray<FSkillDataRow*> AllRows;
        mSkillDataTable->GetAllRows(TEXT("SkillSoundClassSetting"), AllRows);

        for (FSkillDataRow* SkillData : AllRows)
        {
            if (SkillData->SkillAsset)
            {
                if (SkillData->SkillAsset->ProjectileFireSound)
                    SkillData->SkillAsset->ProjectileFireSound->SoundClassObject = SFXClass;
                if (SkillData->SkillAsset->ProjectileHitSound)
                    SkillData->SkillAsset->ProjectileHitSound->SoundClassObject = SFXClass;
            }
        }
    }

    RefreshSkillCache();

    mGameplayHUDWidget = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD"));
}

void USkillManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    for (auto& Pair : mSkillMap)
    {
        int32 SlotIndex = Pair.Key;
        UPlayerSkillData* Skill = Pair.Value;

        if (!Skill || !mSkillCooldownTimersByIndex.Contains(SlotIndex))// TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역!mSkillCooldownTimers.Contains(Skill))
            continue;
        
        // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
        //float& Timer = mSkillCooldownTimers[Skill];
        float& Timer = mSkillCooldownTimersByIndex[SlotIndex];
        Timer -= DeltaTime;

        float CD = Skill->Cooldown;
        float Progress = FMath::Clamp((CD - Timer) / CD, 0.f, 1.f);

        // 스킬  UI 쿨다운바 갱신
        if (mGameplayHUDWidget)
            mGameplayHUDWidget->UpdateSkillProgress(Progress, SlotIndex);

        if (Timer <= 0.0f)
        {
            TryActivateSkill(Skill);
            Timer = CD;
        }

    }
}

void USkillManagerComponent::ApplyUpgrade(const FSkillUpgradeOption& Option)
{
    // ASC 획득
    UAbilitySystemComponent* ASC = Cast<APlayerCharacter>(GetOwner())->GetAbilitySystemComponent();
    if (!ASC) 
        return;

    FGameplayEffectContextHandle EffectContext = ASC->MakeEffectContext();
    EffectContext.AddSourceObject(ASC->GetOwner());

    // Upgrade용 GE Spec 생성
    FGameplayEffectSpecHandle SpecHandle =
        ASC->MakeOutgoingSpec(mUpgradeSkillEffectClass,
            1.0f,       //  <-------  **레벨 : 이 값이 중첩되어 결과값에 영향줌
            EffectContext);

    // TagName 스위치
    // -- 실제 값 삽입
    FGameplayTag UpgradeTag = USkillUpgradeDisplayConverter::ConvertEnumToUpgradeTag(Option.UpgradeType);

    // -- 사후 호출용 구분 태그 삽입 (**중요 -> 태그형식의 독립 스킬 코드)
    // 1. 스킬명 태그
    SpecHandle.Data->DynamicGrantedTags.AddTag(Option.TargetSkillTag);          
    // 2. 업그레이드 종류
    SpecHandle.Data->DynamicGrantedTags.AddTag(UpgradeTag);

    
    // 매칭된 태그와 값 반영
    SpecHandle.Data->SetSetByCallerMagnitude(UpgradeTag, Option.Value);

    // GE 적용
    FActiveGameplayEffectHandle Handle =
        ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

    // Handle 을 매핑해두고싶으면 윗줄에 캡처된 걸 사용할 수 있음
    // mSkillUpgradeHandles.Add(Option.TargetSkillTag, Handle);
    
    // 통계에 반영
    AActor* Owner = GetOwner();
    if (Owner && Owner->GetWorld())
    {
        UGameInstance* GameInstance = Owner->GetWorld()->GetGameInstance();
        if (GameInstance)
        {
            UCombatStatsSubsystem* StatsSystem = GameInstance->GetSubsystem<UCombatStatsSubsystem>();
            if (StatsSystem)
            {
                TMap<ESkillUpgradeType, int32> UpgradeMap;
                UpgradeMap.Add(Option.UpgradeType, 1);

                StatsSystem->UpdateCombatStat(Option.TargetSkillTag, 0, 0, &UpgradeMap, 0);
            }
        }
    }


    // =========================
    // >>> 스킬 바 UI 업데이트 로직
    // =========================

    UPlayerSkillData* ParentSkillData = Option.RowSkillData;

    // 만약 서브 스킬이면 전체 스킬 테이블에서 부모의 스킬을 찾아낸다
    if (IsSubSkillTag(Option.TargetSkillTag))
    {
        for (const auto& Pair : mCachedSkillMap)
        {
            UPlayerSkillData* SkillData = Pair.Value;
            if (SkillData && SkillData->SecondaryProjectileTag == Option.TargetSkillTag)
            {
                ParentSkillData = SkillData;
                break;
            }
        }
    }
    // UI/State 갱신
    const int32* KeyPtr = mSkillMap.FindKey(ParentSkillData);
    if(KeyPtr)
       if(UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
       {
           // 총 업그레이드 횟수를 받아온다 (서브 스킬까지 포함한 모든 업그레이드)
           int32 TotalUpgradeCount = GetTotalUpgradeCount(ParentSkillData->SkillTag);
            HUD->OnSkillUpgraded(*KeyPtr, TotalUpgradeCount);
       }

    
}

float USkillManagerComponent::GetUpgradeCount(const FGameplayTag& SkillTag, ESkillUpgradeType UpgradeType) const
{
    float UpgradeValue;
    float UpgradeUnit;
    float UpgradeCount = -1;
 
    // 누적 업그레이드 값 가져오기
    UpgradeValue = GetUpgradeValue(SkillTag, UpgradeType);

    // 업그레이드 유닛 가져오기
    UpgradeUnit = USkillUpgradeDisplayConverter::GetUpgradeUnitValue(UpgradeType);

    // 업그레이드 횟수 =  총 값 / 유닛
    UpgradeCount = FMath::FloorToFloat(UpgradeValue / UpgradeUnit);


    return UpgradeCount;
}

int32 USkillManagerComponent::GetTotalUpgradeCount(const FGameplayTag& SkillTag) const
{

    bool bIsLastSubSkill = false;

    UPlayerSkillData* SkillData = FindSkillInCache(SkillTag);
    FGameplayTag Tag = SkillTag;

    int32 UpgradeCount = 0;
    while (!bIsLastSubSkill)
    {
        // 이 스킬의 모든 업그레이드 더하기
        for (ESkillUpgradeType Upgrade : TEnumRange<ESkillUpgradeType>())
        {
            UpgradeCount += GetUpgradeCount(Tag, Upgrade);
        }

        // 마지막 스킬인지 확인(연쇄된 서브스킬이 없는지)
        if (SkillData->SecondaryProjectileTag == GAMEPLAYTAG_NOEXIST)
            bIsLastSubSkill = true;

        // 마지막 스킬이 아니면 다음 루프에서 서브스킬 카운트하게끔 변경
        else
        {
            SkillData = FindSkillInCache(SkillData->SecondaryProjectileTag);
            if(SkillData)
                Tag = SkillData->SkillTag;
        }
    }

    return UpgradeCount;
}

float USkillManagerComponent::GetUpgradeValue(const FGameplayTag& SkillTag, const FGameplayTag& UpgradeTag) const
{
    UAbilitySystemComponent* ASC = Cast<APlayerCharacter>(GetOwner())->GetAbilitySystemComponent();
    if (!ASC)
        return -1.0f;

    float TotalValue = 0.0f;

    // GEQuery 정의: DynamicGrantedTags에 SkillTag와 UpgradeTag가 모두 포함된 GE만 필터링
    FGameplayEffectQuery GEQuery;
    GEQuery.CustomMatchDelegate = FActiveGameplayEffectQueryCustomMatch::CreateLambda(
        [SkillTag, UpgradeTag](const FActiveGameplayEffect& Effect)
        {
            return Effect.Spec.DynamicGrantedTags.HasTagExact(SkillTag) &&
                Effect.Spec.DynamicGrantedTags.HasTagExact(UpgradeTag);
        }
    );

    // 핸들 추출
    TArray<FActiveGameplayEffectHandle> Handles = ASC->GetActiveEffects(GEQuery);

    for (const FActiveGameplayEffectHandle& Handle : Handles)
    {
        const FActiveGameplayEffect* SpecPtr = ASC->GetActiveGameplayEffect(Handle);
        if (SpecPtr)
        {
            float BaseValue = SpecPtr->Spec.GetSetByCallerMagnitude(UpgradeTag, false);
            float Level = SpecPtr->Spec.GetLevel();
           
            TotalValue += BaseValue * Level;
        }
    }

    return TotalValue;
}

float USkillManagerComponent::GetUpgradeValue(const FGameplayTag& SkillTag, const ESkillUpgradeType& UpgradeType) const
{
    const FGameplayTag UpgradeTag = USkillUpgradeDisplayConverter::ConvertEnumToUpgradeTag(UpgradeType);

    return GetUpgradeValue(SkillTag, UpgradeTag);
}

void USkillManagerComponent::GetUpgradeValues(const FGameplayTag& SkillTag, FSkillUpgradeValues& OutValues)
{

        OutValues.AddedProjectile =GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("ProjectileCount")
        );
        
        OutValues.AddedDamagePercent = GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("DamagePercent")
        );

        OutValues.AddedFlatDamage =GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("DamageFlat")
        );
        
        OutValues.AddedRadius = GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("ExpandRadius")
        );

        OutValues.AddedPierceCount = GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("PierceCount")
        );

        OutValues.AddedChainCount = GetUpgradeValue(
            SkillTag,
            TAG_UPGRADE("ChainCount")
        );

}

TArray<FActiveGameplayEffectHandle> USkillManagerComponent::GetActiveEffectsWithGrantedTags(UAbilitySystemComponent* ASC, FGameplayTag Tag)
{
    TArray<FActiveGameplayEffectHandle> Matches;
    if (!ASC) 
        return Matches;

    // 쿼리 생성
    FGameplayTagContainer TagContainer(Tag);
    FGameplayEffectQuery GEQuery = FGameplayEffectQuery::MakeQuery_MatchAllEffectTags(TagContainer);


    // 핸들 추출
    TArray<FActiveGameplayEffectHandle> Handles = ASC->GetActiveEffects(GEQuery);

    // 커스텀 태그 검사 추가 (예: DynamicGrantedTags 검사)
    for (const FActiveGameplayEffectHandle& Handle : Handles)
    {
        const FActiveGameplayEffect* Effect = ASC->GetActiveGameplayEffect(Handle);
        if (Effect && Effect->Spec.DynamicGrantedTags.HasTagExact(Tag))
        {
            Matches.Add(Handle);
        }
    }

    return Matches;
}

void USkillManagerComponent::TryActivateSkill(UPlayerSkillData* SkillData) 
{
    APlayerCharacter* OwnerPlayer = Cast<APlayerCharacter>(GetOwner());
    if (!OwnerPlayer || !SkillData) 
        return;

    UAbilitySystemComponent* ASC = OwnerPlayer->GetAbilitySystemComponent();
    if (!ASC) 
        return;

    if (SkillData->SkillAbilityClass)
    {
        // 엑티베이션 이후 단계에서 스킬 정보를 전달 하기 위해 대상 스킬을 캐싱해둔다 
        // 중간에 전달 경로가  끊어지기 때문에 캐싱함
        SetPendingSkillData(SkillData);

        // 엑티베이션 시도 -> 실패 시 캐시 지우기
        bool bActivated = ASC->TryActivateAbilityByClass(SkillData->SkillAbilityClass);
        if (!bActivated)
        {
            // 캐시 제거 **중요함
            ConsumePendingSkillData(SkillData->SkillAbilityClass); 
            UE_LOG(LogTemp, Warning, TEXT("SkillManager :: Activation failed for [%s], cache discarded"), *SkillData->GetName());

            
        }

        if(bActivated)
        {
            // 발사 VFX ---->
            if (SkillData->MuzzleVFX)
            {
                if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetOwner()))
                {
                    if (PC->mNiagaraComponent)
                    {
                        PC->mNiagaraComponent->SetAsset(SkillData->MuzzleVFX);
                        PC->mNiagaraComponent->SetVariableLinearColor(FName("Color"), SkillData->MuzzleColor);
                        PC->mNiagaraComponent->Activate(true);
                    }
                }
            }

            // 발사 SFX ---->
            if (SkillData->ProjectileFireSound)
            {
                UGameplayStatics::PlaySoundAtLocation(GetWorld(), SkillData->ProjectileFireSound, GetOwner()->GetActorLocation());
            }
        }
    }

}

bool USkillManagerComponent::TryActivateSkill(const FGameplayTag& SkillTag, FSecondaryPositionInfo SecondaryInfo)
{
    if (SecondaryInfo.Location != FVector::ZeroVector)
    {
        SetPendingSecondaryInfo(SecondaryInfo);
    }

    if (UPlayerSkillData* SkillData = FindSkillInCache(SkillTag))
    {
        TryActivateSkill(SkillData);
        return true;
    }
    return false;
}

bool USkillManagerComponent::IsUpgradeAllowed(const UPlayerSkillData* SkillData, const ESkillUpgradeType UpgradeType, float CurrentStack) const
{
    int32 Limit = 0;

    switch (UpgradeType)
    {
    case ESkillUpgradeType::AddProjectile:   
        Limit = SkillData->ProjectileCountUpgradeLimit; 
        break;
    case ESkillUpgradeType::DamagePercent:
        Limit = SkillData->PercentDamageUpgradeCountUpgradeLimit; 
        break;
    case ESkillUpgradeType::Damageflat:   
        Limit = SkillData->FlatDamageUpgradeCountUpgradeLimit; 
        break;
    case ESkillUpgradeType::ExpandRadius:     
        Limit = SkillData->AreaRadiusUpgradeLimit; 
        break;
    case ESkillUpgradeType::AddPierceCount:
        Limit = SkillData->PierceCountUpgradeLimit; 
        break;
    case ESkillUpgradeType::AddChainCount:    
        Limit = SkillData->ChainningCountUpgradeLimit; 
        break;
    default: 
        return false;
    }

    return (Limit == -1 || CurrentStack < Limit);
}

bool USkillManagerComponent::IsValidSubSkill(const FGameplayTag& Tag) const
{
    // 보유한 스킬 리스트를 돌며  건네받은 스킬 태그가  세컨더리발사체로 등록되어있는가 확인한다
    int32 Count = mSkillMap.Num();
    for (int32 i = 0; i < Count; ++i)
    {
        if (mSkillMap.FindRef(i)->SecondaryProjectileTag == Tag)
            return true;
    }
    return false;
}

bool USkillManagerComponent::IsSubSkillTag(const FGameplayTag& Tag) const
{
    TArray<FString> TagParts;
    Tag.ToString().ParseIntoArray(TagParts, TEXT("."), true);
    return TagParts.Num() >= 4;
}

TArray<FUpgradeCandidate> USkillManagerComponent::BuildUniformOptionPool()
{
    // 업그레이드 가용 풀 준비 
    // 
    // 전체 선택지를 만든다.
    TArray<FUpgradeCandidate> OptionPool;
    // 모든 스킬 데이터 얻기
    TArray<FSkillDataRow*> AllSkillRows;
    mSkillDataTable->GetAllRows(TEXT("Skill Loading"), AllSkillRows);

    // 존재하는 전체 스킬 리스트를 돌며, 업그레이드 인지(Exist Skill)   New SKill 대상인지 만들어낸다 
    for (const FSkillDataRow* Row : AllSkillRows)
    {
        const FGameplayTag& SkillTag = Row->SkillTag;

        bool bIsSkillToBeUpgraded = false;

        // A. 업그레이드인지 찾기 
        //      1.  기존 스킬 중 Sub 가 아닌 스킬이면 업그레이드 대상
        //      2.  기존 스킬에는 없지만 Sub 이고 기존 스킬의 Sub 면 업그레이드 대상
        
        // 기존 스킬에 없지만 서브 스킬이면 기존 보유스킬의 서브인지 확인한다 
        if (!FindSkillByTag(SkillTag) && IsSubSkillTag(SkillTag) && IsValidSubSkill(SkillTag))
        {
            bIsSkillToBeUpgraded = true;
        }
        // 기존 스킬에 있으면 업그레이드 가능 요소를 전부 개별 Pool 요소로 만들어낸다
        else if (FindSkillByTag(SkillTag))
        {
            bIsSkillToBeUpgraded = true;                      
        }

        if (bIsSkillToBeUpgraded)
        {
            for (ESkillUpgradeType UpgradeType : TEnumRange<ESkillUpgradeType>())
            {
                // 이 항목은 무시한다
                if (UpgradeType == ESkillUpgradeType::MEMBERCOUNT)
                    continue;

                FUpgradeCandidate PoolElement;

                // 순회 중인 업그레이드 타입에 대해 업그레이드가 가능하다면 true
                bool bAddThisUpgrade = false;

                // =========================
                //  이 업그레이드 타입에 대해서 업그레이드가 가능하다면 풀에 추가한다
                
                if(IsUpgradeAllowed(FindSkillInCache(Row->SkillTag), UpgradeType, GetUpgradeCount(SkillTag, UpgradeType)))
                {
                    PoolElement.SkillTag = SkillTag;
                    PoolElement.RewardType = ERewardType::Upgrade;
                    PoolElement.UpgradeType = UpgradeType;
                    bAddThisUpgrade = true;

                    OptionPool.Add(PoolElement);
                }
            }
            // 이 스킬은 업그레이드로 들어갔으므로 다음 목록으로 패스한다.
            continue;
        }
        
        // 현재 스킬에 없는  스킬이고 세컨더리가 아니고 남은 슬롯이 있다면 신규스킬로 풀에 만든다
        if (!FindSkillByTag(SkillTag) && !IsSubSkillTag(SkillTag) && mSkillMap.Num() < mMaxSkillSlot)
        {
            FUpgradeCandidate PoolElement;

            PoolElement.SkillTag = SkillTag;
            PoolElement.RewardType = ERewardType::NewSkill;
            PoolElement.UpgradeType = ESkillUpgradeType::MEMBERCOUNT;

            OptionPool.Add(PoolElement);
        }
    }

    // 생성한 전체 풀을 반환한다
    return OptionPool;
}

TArray<FSkillUpgradeOption> USkillManagerComponent::CreateUpgradeOptions(int32 NumberToGenerate)
{
    // 전체 가능한 SelectionPool 만들기
    TArray<FUpgradeCandidate> SelectionPool = BuildUniformOptionPool();

    //SelectionPool 을 랜덤 시드 기반으로 섞기
    Algo::RandomShuffle(SelectionPool);

    // 선택한 개수만큼 뽑는다, 단 목록자체가 요청한 개수보다 적다면 더 적은 쪽으로 만들어낸다
    int32  ActualGenerateCount = FMath::Min(NumberToGenerate, SelectionPool.Num());

    if (ActualGenerateCount <= 0)
        return TArray<FSkillUpgradeOption>();

    // 최종으로 전달할 업그레이드(새스킬) 목록
    TArray<FSkillUpgradeOption> FinalOptions;

    for (int32 i = 0; i < ActualGenerateCount; ++i)
    {
        UPlayerSkillData* SkillData = FindSkillInCache(SelectionPool[i].SkillTag);

        // 혹시 SkillData DB 에서 못 찾으면 패스 
        // (이전 함수에서 다 통과하면서 생성된 이상 그럴리가 없긴 함...)
        if (!SkillData)
            continue;

        // 업그레이드 옵션 만들기
        FSkillUpgradeOption Option;
        
        //FString BaseName = FString::Printf(TEXT("[%s]\n\n"), SkillData->SkillDisplayName);
        FString BaseName = "[" + SkillData->SkillDisplayName + "]\n\n";

        // 구분되는 데이터 부분
        switch (SelectionPool[i].RewardType)
        {
        case ERewardType::Upgrade:
        {
            float UpgradeCount = GetUpgradeCount(SelectionPool[i].SkillTag, SelectionPool[i].UpgradeType);
            UpgradeCount = FMath::FloorToFloat(UpgradeCount);

            float UpgradeUnit = USkillUpgradeDisplayConverter::GetUpgradeUnitValue(SelectionPool[i].UpgradeType);

            FString UpgradeString = USkillUpgradeDisplayConverter::ConvertEnumToUpgradeString(SelectionPool[i].UpgradeType, UpgradeUnit);
            
            // 기본 이름에 업그레이드 문자 더하기 
            // 결과물 예시
            // 
            // [스킬이름]
            // 
            // 업그레이드 [XXX 추가 + x]  
            //
            BaseName += UpgradeString;

            // 현재 누적 업그레이드 표기
            Option.Description = FText::FromString(UpgradeCount > 0
                ? FString::Printf(TEXT("누적 업그레이드 x %0.f"), UpgradeCount)
                : TEXT("기존 업그레이드 없음"));
            Option.Value = UpgradeUnit;
            break;
        }
        case ERewardType::NewSkill:
            // 스킬의 설명 표기
            Option.Description = SkillData->SkillDescription;;
            break;
        }

        // 공통 처리 부분
        
        Option.DisplayName = FText::FromString(BaseName);
        Option.RewardType = SelectionPool[i].RewardType;
        Option.RowSkillData = FindSkillInCache(SelectionPool[i].SkillTag);
        Option.TargetSkillTag = SelectionPool[i].SkillTag;
        Option.UpgradeType = SelectionPool[i].UpgradeType;
        
        FinalOptions.Add(Option);
    }


    return FinalOptions;
}

// TODO(승학) 
// 업그레이드 생성 개선 작업 중 이전 코드 백업 -. 
// !! 아직 지우지 말 것 !!
// 
//TArray<FSkillUpgradeOption> USkillManagerComponent::CreateUpgradeOptions(int32 NumberToGenerate)
//{
//
//// =========================
//// >>> 캐싱된 DB로 부터 시드 만들기
//// =========================
// 
//    // 데이터 테이블 캐시를 갱신한다.
//    RefreshSkillCache();
//
//    // 반환할 선택지 목록  객체 생성
//    TArray<FSkillUpgradeOption> SelectionsGenerated;
//
//    // 모든 가능한 스킬목록을 담을 풀을 만든다  -> 캐싱된 DB 로 부터
//    TArray<FGameplayTag> SelectionPool;
//    
//    // 스킬 리스트가 이미 꽉찼으면 업그레이드만 나오게 한다
//    if (mSkillMap.Num() == mMaxSkillSlot)
//    {
//        for (const auto& Pair : mSkillMap)
//        {
//            if (Pair.Value)
//            {
//                SelectionPool.Add(Pair.Value->SkillTag);
//            }
//        }
//    }
//    else
//    { 
//        //스킬에 빈자리가 있다면 뉴 스킬도 포함가능하게 한다
//        mCachedSkillMap.GetKeys(SelectionPool);
//    }
//
//    // 랜덤 셔플하기
//    SelectionPool.Sort(
//        [](const FGameplayTag&, const FGameplayTag&) 
//        { 
//            return FMath::RandBool(); 
//        }
//    );
//
//    // 원하는 개수만큼 추출 (셔플했으니 순서대로 원하는 개수 뽑기만 함)
//    TArray<UPlayerSkillData*> SelectedSkills;
//
//    int32 CurrentIndex = 0;
//
//    // SelectionPool.Num() 이  요구한 생성 수량보다 부족하면
//    // CurrentIndex 를 순환시켜서 셔플을 반복하며
//    // 이미 선택된 SkillData 도 재활용해서 NumberToGenerate 를 만족하는 풀을 만들도록 함
//    while (SelectedSkills.Num() < NumberToGenerate)
//    {
//        // 인덱스를 풀 길이 기준으로 감싸줌
//        const int32 WrappedIndex = CurrentIndex % SelectionPool.Num();
//
//        const FGameplayTag& SelectedTag = SelectionPool[WrappedIndex];
//
//        if (UPlayerSkillData* SkillData = mCachedSkillMap.FindRef(SelectedTag))
//        {
//            SelectedSkills.Add(SkillData);
//        }
//
//        ++CurrentIndex;
//    }
//
//    // 데이터리스트에 수량부족할떄 크래시 있어서 해제하고 수정코드 (바로위) 대체
//    //for (int32 i = 0; i < NumberToGenerate; ++i)
//    //{
//    //    SelectedSkills.Add(mCachedSkillMap[SelectionPool[i]]);
//    //}
//
//
//// =========================
//// >>> 시드를 바탕으로 구조체 만들기 
////       (구조체는 선택지를 표현하는  정보)
//// =========================
//    // 선택된 후보들을 업그레이드인지 추가하는지 판별하여 구조체로 생산한다
//    for (int32 i = 0; i < SelectedSkills.Num(); ++i)
//    {
//        // 공통 구역 작성 
//        FSkillUpgradeOption ThisOption;
//
//        // 2. 스킬 태그
//        ThisOption.TargetSkillTag = SelectedSkills[i]->SkillTag;
//        // 3.  스킬 로우데이터
//        ThisOption.RowSkillData = SelectedSkills[i];
//
//        FString DisplayName = FString::Printf(TEXT("[%s]\n\n"), *(SelectedSkills[i])->SkillDisplayName);
//
//        // 4. 분기 :: 기존에 보유한 스킬인가 아닌가?
//        bool bFound = false;
//        for (const auto& SkillPair : mSkillMap)
//        {
//            if (SelectedSkills[i] == SkillPair.Value)
//            {
//                // 4a  기존 스킬에 있는 경우 
//
//                // 4a  1 리워드 타입 결정 :: 업그레이드
//                ThisOption.RewardType = ERewardType::Upgrade;
//
//                // 4a  2 어떤 업그레이드를 할지 결정 -> 랜덤 int32 생성 후 다시 열거형 값 변환
//                // 단 시스템상 한계에 봉착된 업그레이드는 나와서는 안된다
//                bool bUpgradeTypePassed = false;
//                
//                int32 RetryCount = 0;       // 반복
//
//                while (!bUpgradeTypePassed)
//                {
//
//                    // =========================
//                    // >>> 한 프레임 내에서도 구분이 
//                    //          가능한 난수 생성 로직
//                    //          정밀한시간 x 메모리주소x 인덱스 x 시도회수 를 모두 혼합하여 --> FinalSeed 
//                    // =========================
//
//                    UPlayerSkillData* SkillInstance = SelectedSkills[i];
//
//                    // 정밀 시간
//                    double PreciseTime = FPlatformTime::Seconds();
//
//                    // 기본 포인터 시드
//                    int64 PointerSeed = reinterpret_cast<int64>(SkillInstance) & 0xFFFFFFFF;
//
//                    // 스킬포인터 +  (인덱스*매직넘버) + (재시도회수 * 매직넘버)  + 매우정밀한시간  모두 반영해서 시드 만들기. 이제 중복 없겠지 ㅋㅋ
//                    int64 RawSeed = PointerSeed + (i * 73856093LL) + (RetryCount * 62431LL) + static_cast<int64>(PreciseTime * 100000);
//
//                    // 수가 너무 클 수 있으니까 한 번 더 프로세싱...하자
//                    int32 FinalSeed = static_cast<int32>(RawSeed & 0x7FFFFFFF);  
//
//                    FRandomStream RandomStream(FinalSeed);
//
//                    // 시드를 통한 난수로 최종 업그레이드 결정
//                    int32 RandomUpgrade = RandomStream.RandRange(0, static_cast<int32>(ESkillUpgradeType::MEMBERCOUNT) - 1);
//
//
//                    // 난수 열거형으로 변환
//                    ESkillUpgradeType PendingUpgradeConfirm = static_cast<ESkillUpgradeType>(RandomUpgrade);
//
//                    FGameplayTag UpgradeTag = USkillUpgradeDisplayConverter::ConvertEnumToUpgradeTag(PendingUpgradeConfirm);
//
//                    // 뽑기한 업그레이드에 대해서 이미 가지고 있는 업그레이드 총량 계산하기
//                    float StackedUpgradeValue = GetUpgradeValue(ThisOption.TargetSkillTag, UpgradeTag);
//                    // 업그레이드 유닛 구하기 
//                    float UnitValue = USkillUpgradeDisplayConverter::GetUpgradeUnitValue(PendingUpgradeConfirm);
//
//                    // 업그레이드 회수 구하기 (총량 / 유닛)
//                    int32 StackedCount = FMath::FloorToInt32(StackedUpgradeValue / UnitValue);
//
//                    switch (PendingUpgradeConfirm)
//                    {
//                    case ESkillUpgradeType::AddProjectile:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->ProjectileCountUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->ProjectileCountUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    case ESkillUpgradeType::DamagePercent:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->PercentDamageUpgradeCountUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->PercentDamageUpgradeCountUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    case ESkillUpgradeType::Damageflat:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->FlatDamageUpgradeCountUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->FlatDamageUpgradeCountUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    case ESkillUpgradeType::ExpandRadius:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->AreaRadiusUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->AreaRadiusUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    case ESkillUpgradeType::AddPierceCount:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->PierceCountUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->PierceCountUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    case ESkillUpgradeType::AddChainCount:
//                        // 무제한이거나 아직 한계에 도달 안했으면 수용, 아니면 다시 업그레이드 뽑기
//                        if (ThisOption.RowSkillData->ChainningCountUpgradeLimit == -1)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        else if (ThisOption.RowSkillData->ChainningCountUpgradeLimit > StackedCount)
//                        {
//                            bUpgradeTypePassed = true;
//                            break;
//                        }
//                        break;
//                    }
//
//                    // 생성한 업그레이드가 유효하면 이 업그레이드에 컨펌 -> 기록
//                    if (bUpgradeTypePassed)
//                    {
//                        // 4a 2.  업그레이드 목표 기록
//                        ThisOption.UpgradeType = PendingUpgradeConfirm;
//                        // 4a 3.  업그레이드 추가 단위 기록
//                        ThisOption.Value = UnitValue;
//
//                        // UI 영역 
//                         //      4a 4 이름표  -->  [스킬명] \n\n '업그레이드'  [업그레이드명 + 추가량] 
//                        DisplayName += USkillUpgradeDisplayConverter::ConvertEnumToUpgradeString(ThisOption.UpgradeType, ThisOption.Value);
//                        ThisOption.DisplayName = FText::FromString(DisplayName);
//
//                        //      4a 5  디스크립션 작성 -> 현재 업그레이드 수치 표기 
//                        if (UpgradeTag == GAMEPLAYTAG_NOEXIST)
//                            ThisOption.Description = FText::FromString(FString::Printf(TEXT("업그레이드 태그 확인 불가")));
//                        else
//                        {
//                            // 현재 업그레이드 [CurrentUpgradeValue]
//                            FString OutDescription;
//
//                            if(StackedCount == 0)
//                                OutDescription = FString::Printf(TEXT("현재 누적 업그레이드 없음"));
//                            else
//                                OutDescription = FString::Printf(TEXT("현재 누적 업그레이드 x %d"), StackedCount);
//
//                            ThisOption.Description = FText::FromString(OutDescription);
//                        }
//                        bFound = true;
//                        break;
//                    }
//                }
//            }
//        }
//
//        // 2. 기존 스킬 리스트에서 찾지 못한 경우
//        //  보유하지 않은 스킬인 경우 --> 추가형 구조체로 기록
//        if (!bFound)
//        {
//            // 4b  기존 스킬에 없는  경우 
//            // 4b  1 리워드 타입 결정 :: 새로운 스킬 추가
//            ThisOption.RewardType = ERewardType::NewSkill;
//
//            // UI 영역 
//            //    4b 2 이름표  -->  스킬명 '업그레이드'  [업그레이드명 + 추가량] 
//            ThisOption.DisplayName = FText::FromString(DisplayName);
//
//            //  원본 디스크립션 가져오기
//            ThisOption.Description = SelectedSkills[i]->SkillDescription;
//        }
//
//        // 이 업그레이드 선택지를 전체 목록에 추가
//        SelectionsGenerated.Add(ThisOption);
//    }
//
//    // 생성된 전체 선택지 목록을 반환
//    return SelectionsGenerated;
//}
//

// 스킬 리스트에서 비어있는 슬롯 반환함
int32 USkillManagerComponent::FindNextAvailableSlot() const
{
    for (int32 SlotIndex = 0; SlotIndex < mMaxSkillSlot; ++SlotIndex)
    {
        if (!mSkillMap.Contains(SlotIndex))
            return SlotIndex;
    }
    return INDEX_NONE;
}

// [Function] AddSkill
// Description: 스킬을 스킬매니저 리스트에 추가하고 쿨다운 타이머에 등록한다
// Parameters:
//     - UPlayerSkillData* NewSkill : 추가할 스킬의 주소
//     - int32  SlotIndex : 추가할 슬롯 위치 (리스트의 위치랑 무관하고 UI 랑 매칭하기 위한 값)
// Returns: bool - 추가 성공 시 true 반환
bool USkillManagerComponent::AddSkill(UPlayerSkillData* NewSkill)
{
    if (!NewSkill || !GetOwner() || mSkillMap.Num() >= mMaxSkillSlot)
        return false;

    int32   NextEmptySlot= FindNextAvailableSlot();

    APlayerCharacter* Pl = Cast<APlayerCharacter>(GetOwner());
    if (!Pl)
        return false;

    UAbilitySystemComponent* ASC = Pl->GetAbilitySystemComponent();
    if (!ASC || !NewSkill->SkillAbilityClass)
        return false;
    
    //새 어빌리티 등록하기 -> 레벨 1 
    FGameplayAbilitySpec    Spec(NewSkill->SkillAbilityClass, 1);
    FGameplayAbilitySpecHandle Handle = ASC->GiveAbility(Spec);

   // 컴포넌트 내부 리스트와 타이머에 등록시키기
    mSkillMap.Add(NextEmptySlot, NewSkill);
    // **매우 중요 RemoveSkill 등에서 정확한 어빌리티까지 추적제거하기 위해서는 매핑으로 기억해두어야 한다  
    
    // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    /*mSkillSpecMap.Add(NewSkill, Handle);        
    mSkillCooldownTimers.Add(NewSkill, NewSkill->Cooldown);*/

    mSkillSpecMapByIndex.Add(NextEmptySlot, Handle);
    mSkillCooldownTimersByIndex.Add(NextEmptySlot, NewSkill->Cooldown);

    // 스킬 UI 에 이 스킬 셋업 
    /*if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
    {*/
    if(mGameplayHUDWidget)
        mGameplayHUDWidget->SetSkillSlotUI(NewSkill, NextEmptySlot);  

    UE_LOG(LogTemp, Warning, TEXT("SkillManagerComponent :: Skill [%s] Registered at Slot [%d]"), *NewSkill->GetName(), NextEmptySlot);
    return true;

    // 사운드 매니저 설정
    //UCustomGameInstance* CGI = Cast<UCustomGameInstance>(GetOwner()->GetGameInstance());
    //if (CGI)
    //{
    //    UGameFXManager* FXManager = CGI->GetFXManager();
    //    if (FXManager)
    //    {
    //        USoundClass* SFXClass = FXManager->GetSFXClass();
    //        if (mSkillMap.FindRef(NextEmptySlot)->ProjectileFireSound)
    //            mSkillMap.FindRef(NextEmptySlot)->ProjectileFireSound->SoundClassObject = SFXClass;
    //        if (mSkillMap.FindRef(NextEmptySlot)->ProjectileHitSound)
    //            mSkillMap.FindRef(NextEmptySlot)->ProjectileHitSound->SoundClassObject = SFXClass;
    //    }
    //}
            
}

bool USkillManagerComponent::ReplaceSkill(int32 Index, UPlayerSkillData* NewSkill)
{
    if (!NewSkill || Index < 0 || Index >= mMaxSkillSlot || !mSkillMap.Contains(Index))
        return false;

    APlayerCharacter* Pl = Cast<APlayerCharacter>(GetOwner());
    if (!Pl)
        return false;

    UAbilitySystemComponent* ASC = Pl->GetAbilitySystemComponent();
    if (!ASC || !NewSkill->SkillAbilityClass)
        return false;

    // 기존 SkillData 로 SpecHandle* 를 구해서 (매핑해놓았기 때문에 찾을 수 있음)
    // 대체된 녀석은 어빌리티에서 제거함
    UPlayerSkillData* OldSkill = mSkillMap[Index];
    if (OldSkill && OldSkill->SkillAbilityClass)
    {
        // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
        //// 매핑된 SpecHandle 기반 제거
        //if (FGameplayAbilitySpecHandle* OldHandlePtr = mSkillSpecMap.Find(OldSkill))
        //{
        //    ASC->ClearAbility(*OldHandlePtr);
        //    mSkillSpecMap.Remove(OldSkill);
        //    UE_LOG(LogTemp, Warning, TEXT("ReplaceSkill :: Old SpecHandle Cleared"));
        //}

        //mSkillCooldownTimers.Remove(OldSkill);

        if (mSkillSpecMapByIndex.Contains(Index))
        {
            ASC->ClearAbility(mSkillSpecMapByIndex[Index]);
            mSkillSpecMapByIndex.Remove(Index);
            UE_LOG(LogTemp, Warning, TEXT("ReplaceSkill :: Old SpecHandle Cleared"));
        }

        mSkillCooldownTimersByIndex.Remove(Index);


    }

    // 교체할 스킬을 기준으로 새 어빌리티 등록
    FGameplayAbilitySpec NewSpec(NewSkill->SkillAbilityClass, 1);
    FGameplayAbilitySpecHandle NewHandle = ASC->GiveAbility(NewSpec);
    
    // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    // mSkillSpecMap.Add(NewSkill, NewHandle); // 매핑 등록

    mSkillSpecMapByIndex.Add(Index, NewHandle);
    mSkillCooldownTimersByIndex.Add(Index, NewSkill->Cooldown);

    // 교체된 스킬 SkillList 및 쿨타임 등록
    mSkillMap[Index] = NewSkill;
   // mSkillCooldownTimers.Add(NewSkill, NewSkill->Cooldown);

    // UI 연동
    if(mGameplayHUDWidget)
        mGameplayHUDWidget->SetSkillSlotUI(NewSkill, Index);

    UE_LOG(LogTemp, Warning, TEXT("SkillManagerComponent :: Skill [%d] -> %s Swapped "), Index, *NewSkill->GetName());
    return true;
}

bool USkillManagerComponent::RemoveSkill(int32 Index)
{
    if (Index < 0 || Index >= mMaxSkillSlot || !mSkillMap.Contains(Index))
        return false;

    UPlayerSkillData* SkillToRemove = mSkillMap[Index];
    if (!SkillToRemove || !SkillToRemove->SkillAbilityClass)
        return false;

    APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner());
    if (!Player)
        return false;

    UAbilitySystemComponent* ASC = Player->GetAbilitySystemComponent();
    if (!ASC)
        return false;

    // SpecHandle 기반 제거
    // // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    //if (FGameplayAbilitySpecHandle* HandlePtr = mSkillSpecMap.Find(SkillToRemove))
    if (FGameplayAbilitySpecHandle* HandlePtr = mSkillSpecMapByIndex.Find(Index))
    {
        FGameplayAbilitySpecHandle Handle = *HandlePtr;
        ASC->ClearAbility(Handle);
        // // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
        //mSkillSpecMap.Remove(SkillToRemove);
        mSkillSpecMapByIndex.Remove(Index);
        UE_LOG(LogTemp, Warning, TEXT("RemoveSkill :: SpecHandle-based Clear succeeded"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("RemoveSkill :: SpecHandle not found, fallback Clear skipped"));
    }

    // 스킬 리스트 및 타이머 정리
    // // // TODO(승학) 2025-07-19 (키 값 인덱스로 교체) 중첩 교체 버그 해결을 위한 인덱스 처리  - - - 컨펌 후 삭제 - - -  스킬교체중단버그임시작업구역
    //mSkillCooldownTimers.Remove(SkillToRemove);
    mSkillCooldownTimersByIndex.Remove(Index);
    mSkillMap.Remove(Index);

    // 대응되는 스킬 UI 에서 슬롯 초기화 시키기
    if(mGameplayHUDWidget)
        mGameplayHUDWidget->HideSkillSlotUI(Index);

    UE_LOG(LogTemp, Warning, TEXT("SkillManagerComponent :: Skill [%d] Removed "), Index);

    return true;
}

UPlayerSkillData* USkillManagerComponent::GetSkillByIndex(int32 Index) const
{
    if(mSkillMap.Contains(Index))
        return mSkillMap[Index];

        return nullptr;
}

int32 USkillManagerComponent::GetSkillCount() const
{
    return mSkillMap.Num();
}

void USkillManagerComponent::InitializeDefaultSkills()
{
    //APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner());
    //if (!Player) 
    //    return;

    //// 기본 스킬 데이터 생성
    //UPlayerSkillData* DefaultSkill = NewObject<UPlayerSkillData>(this, UPlayerSkillData::StaticClass());

    //if (!DefaultSkill) 
    //    return;
    
    //미리 데이터 에셋으로 초기스킬 만들어두고 추가 할때
    if (mSkillMap.Num() == 0)
    {
        AddSkill(mDefaultSkill);
    }
    //if (!mDefaultSkill)
    //    return;

    //if(!AddSkill(mDefaultSkill))
    //{
    //    UE_LOG(LogTemp, Warning, TEXT("Failed to Regist default skill"));
    //}
    //else
    //{
    //    UE_LOG(LogTemp, Warning, TEXT("The Default Skill Registered Successful"));
    //}
}

UPlayerSkillData* USkillManagerComponent::FindSkillByClass(TSubclassOf<UGameplayAbility> AbilityClass) const
{
    for (const auto& Pair : mSkillMap)
    {
        const UPlayerSkillData* Skill = Pair.Value;
        if (Skill && Skill->SkillAbilityClass == AbilityClass)
        {
            return const_cast<UPlayerSkillData*>(Skill);
        }
    }

    return nullptr;
}

UPlayerSkillData* USkillManagerComponent::FindSkillByTag(const FGameplayTag& SkillTag) const
{
    for (const auto& Pair : mSkillMap)
    {
        const UPlayerSkillData* Skill = Pair.Value;
        if (Skill && Skill->SkillTag == SkillTag)
            return const_cast<UPlayerSkillData*>(Skill);
    }
    return nullptr;
}

// [Function] AddSkillByTag
// Description: 디버깅 용 콘솔명령 룰 : 원하는 스킬을 즉시 추가합니다
// Parameters:
//      - const FString& TagString : 스킬을 구분할 수 있는 식별자
void USkillManagerComponent::AddSkillByTag(const FString& TagString)
{
    const FGameplayTag SkillTag = FGameplayTag::RequestGameplayTag(*TagString);
    if (mSkillMap.Num() >= mMaxSkillSlot)
        return;

    // 캐싱된 맵에서 바로 조회 (탐색 O(1))
    if (mCachedSkillMap.Contains(SkillTag))
    {
        UPlayerSkillData* SkillData = mCachedSkillMap[SkillTag];
        if (SkillData)
        {
            AddSkill(SkillData);
            UE_LOG(LogTemp, Warning, TEXT("Skill Added :: [%s]"), *SkillData->GetName());
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Skill Tag Found in Cache but Asset is NULL :: [%s]"), *TagString);
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Skill Tag Not Found in Cache :: [%s]"), *TagString);
    }
}

bool  USkillManagerComponent::IsCacheEmpty()
{
    return mCachedSkillMap.Num() == 0;
}

void USkillManagerComponent::RefreshSkillCache()
{
    CacheAllSkills();
    UE_LOG(LogTemp, Warning, TEXT("Skill Cache Refreshed! Total: %d Skills"), mCachedSkillMap.Num());
}

void USkillManagerComponent::CacheAllSkills()
{
   mCachedSkillMap.Empty();

    TArray<FSkillDataRow*> AllRows;
    mSkillDataTable->GetAllRows(TEXT("SkillCache"), AllRows);

    UE_LOG(LogTemp, Warning, TEXT("[0806] Row for start"));
    for (const FSkillDataRow* Row : AllRows)
    {
        if (Row && Row->SkillAsset.IsValid())
        {
            FString Text = Row->SkillAsset->GetFName().ToString();
            UE_LOG(LogTemp, Warning, TEXT("[0806] Skill Data Name : %s"), *Text);
            mCachedSkillMap.Add(Row->SkillTag, Row->SkillAsset.Get());
        }
        else
        {
            mCachedSkillMap.Add(Row->SkillTag, Row->SkillAsset.LoadSynchronous());
        }
    }
    UE_LOG(LogTemp, Warning, TEXT("[0806] Row for end"));
}

UPlayerSkillData* USkillManagerComponent::FindSkillInCache(const FGameplayTag& SkillTag) const
{
    if (mCachedSkillMap.Contains(SkillTag))
        return mCachedSkillMap[SkillTag];

    return nullptr;
}
