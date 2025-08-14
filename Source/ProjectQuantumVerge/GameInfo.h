
// Filename: GameInfo.h
// Description: 공통으로 사용할 목적의 enum , struct 등 정의와 전처리기, 매크로 등을 선언하는 구역
// Author: 현승학
// Date: 2025-07-08
// Related: Core Game Header

#pragma once

//#include "Engine.h"
#include "EngineMinimal.h"
#include "EngineUtils.h"

#include "Algo/RandomShuffle.h"                       // 셔플 알고리즘

//충돌처리
#include "Engine/DamageEvents.h"

//데이터에셋 
#include "Engine/DataAsset.h"                   //스킬을 데이터화 하기 위해 포함
#include "Engine/DataTable.h"

//GAS 관련 전처리
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemGlobals.h"

// GAS/GA 관련 전처리
#include "GameplayAbilitySpec.h"
#include "GameplayTagContainer.h"

// GAS/GE 관련 전처리
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"        //FGameplayEffectModCallbackData 및  FGameplayModifierEvaluatedData 사용 시

//Niagara 관련 전처리
#include "NiagaraFunctionLibrary.h"			//나이아가라기능라이브러리
#include "NiagaraComponent.h"					//나이아가라 사용을 위해 필요

//위젯 관련
#include "Components/WidgetComponent.h"     //엑터에 HP 바 worldspace 로 부착할 떄 필요
#include "Components/DecalComponent.h"

//수학라이브러리
#include "Utilities/AnimMathUtility.h"

#include "GameInfo.generated.h"



//#include 
// ==================================
//		매크로
// >>> GAS Getter, Setter, Initter 자동화 
//	Author: 현승학
// Date: 2025-07-09		
// ==================================
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName)	\
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName)		\
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)		\
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)		\
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

#define SKILLSLOT_NUM_MAX      5




//#include 
// ==================================
//		매크로
// >>> GAS GameTag 자동화
//	Author: 현승학
// Date: 2025-07-30		
// =================================
#define GAMEPLAYTAG_NOEXIST     FGameplayTag::RequestGameplayTag(TEXT("ERROR.NOEXIST"))

#define TAG_FREEZE                       FGameplayTag::RequestGameplayTag(TEXT("System.Freeze"))
#define TAG_FREEZEABLE(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("System.Freezeable") : FString("System.Freezeable.") + FString(TagSuffix))) \
    )
#define TAG_FREEZEABLEPLAYER           FGameplayTag::RequestGameplayTag(TEXT("System.Freezeable.Player"))
#define TAG_FREEZEABLEENEMY            FGameplayTag::RequestGameplayTag(TEXT("System.Freezeable.Enemy"))

#define GAMEPLAYTAG_NOEXIST     FGameplayTag::RequestGameplayTag(TEXT("ERROR.NOEXIST"))

#define TAG(TagName)                   FGameplayTag::RequestGameplayTag(TEXT(TagName))

#define TAG_SKILL(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("Skill.Projectile") : FString("Skill.Projectile.") + FString(TagSuffix))) \
    )

#define TAG_STATE(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("State") : FString("State.") + FString(TagSuffix))) \
    )

#define TAG_DAMAGE(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("Damage") : FString("Damage.") + FString(TagSuffix))) \
    )

#define TAG_DATA(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("Data") : FString("Data.") + FString(TagSuffix))) \
    )

#define TAG_UPGRADE(TagSuffix) \
    FGameplayTag::RequestGameplayTag( \
        FName(*((FString(TagSuffix).IsEmpty()) ? FString("Data.Upgrade") : FString("Data.Upgrade.") + FString(TagSuffix))) \
    )


//콘솔 명령어 추가 ShowDebugLines  
//DebugLines 구문에 이 값을 기준으로 출력하게 분기처리를 하면 실시간으로 켜고끄는게 편리합니다
static TAutoConsoleVariable<int32> CVarDebugLines(
	TEXT("ShowDebugLines"),
	0,
	TEXT("디버그 라인 표시 여부 (1=켜기, 0=끄기)"),
	ECVF_Cheat
);

// ==================================
//		공용 함수 -> 태그 시스템 용
// >>> 해당 태그 이하 태그 포함 하나라도 갖고 있는지 여부 반환
//	Author: 현승학
// Date: 2025-08-02		
// =================================
static bool HasAnyTagWithParent(const FGameplayTagContainer& TagContainer, const FGameplayTag& ParentTag)
{
    for (const FGameplayTag& Tag : TagContainer)
    {
        if (Tag.MatchesTag(ParentTag))
        {
            return true;
        }
    }
    return false;
}

static bool IsFourthLayerMatch(const FGameplayTag& Tag, const FString& TargetLayer)
{
    FString TagString = Tag.ToString();
    TArray<FString> Layers;
    TagString.ParseIntoArray(Layers, TEXT("."), true);

    // 최소 4단계 구조인지 확인
    if (Layers.Num() >= 4)
    {
        return Layers[3] == TargetLayer;
    }
    return false;
}

UENUM(BlueprintType)
enum class EGameCompletionType : uint8
{
    InProgress,
    Completed,
    Failed
};

UENUM(BlueprintType)
enum class EGameDifficulty : uint8
{
    Normal,
    Singularity,
    Chaos
};

USTRUCT()
struct FSecondaryPositionInfo
{
    GENERATED_BODY()

    FVector         Location = FVector::ZeroVector;
    FVector         FwdVector = FVector::ZeroVector;
    FRotator        Rotation = FRotator::ZeroRotator;
};

//이 열거형으로 스킬의 발사 타입을 구분하고 분기처리할 수 있습니다.
UENUM(BlueprintType)
enum class ESkillType : uint8
{
	ProjectileDamage,						//일반 투사체 
    ProjectileDamageOnTime,			    //지속피해입히는 투사체
	AreaDamage,					//투사체 없이 즉시 영역에 효과 주는 것
    AreaDamageOnTime,                       // 영역에 지속피해
	
};

//이 구조체는 스킬의 GE  타입을 정의합니다 데미지/효과등의 전투이펙트  처리를 위해선 이 것의 정의가 매우 중요합니다-> 스킬데이터 멤버로 들어갑니다.
USTRUCT(BlueprintType)
struct FSkillEffectInfo
{
    GENERATED_BODY()

    // GE 클래스: 각 이펙트 종류를 BP로 지정 가능
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TSubclassOf<UGameplayEffect> EffectClass;

    // 이펙트 목적 태그 (예: 피해, 상태이상 등) -> SetByCalleraller 로 전달할떄 쓰는 태그입니다
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FGameplayTag DataValueTag;               // 예: "Data.Damage",  "Data.StunChance"

    // 이펙트 레벨
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               EffectLevel = 1.0f;

    // 이펙트 베이스 값 
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               BaseEffectScaleMin;

    // 이펙트 베이스 값 
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               BaseEffectScaleMax;

    // 이펙트 또는 배율 등 (옵션)
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               Magnitude = 1.0f;

    // 이펙트 결정 확률 (-1 이면 반드시 발동, 0 - 1.0 사이면 확률에 기반)
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               Probability = -1.0f;

    //DoT  ---> 기본 지속 시간
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               Duration = -1.0f;

    //틱 간격
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float               TickInterval = -1.0f;

    // 추가: 데미지 속성 구분
    UPROPERTY(EditAnywhere)
    FGameplayTag DamageTypeTag; // 예: "Damage.Physical", "Damage.Fire"

    // 추가: 효과 유형 구분
    UPROPERTY(EditAnywhere)
    FGameplayTag EffectTypeTag; // 예: "Effect.Damage", "Effect.Stun"

    // 추가: 상태이상 부여용 태그
    UPROPERTY(EditAnywhere)
    FGameplayTag StateApplyTag; // 예: "State.Slow", "State.Stunned"

    // 추가: 추가 전달할 태그나 조건 분기용
    UPROPERTY(EditAnywhere)
    TArray<FGameplayTag> ConditionalTags;


    // 조건부 트리거 여부 등 이펙트 관련 확장 시 여기에 계속 추가합니다 
};

USTRUCT(BlueprintType)
struct FSkillVFXInfo
{
    GENERATED_BODY()

    //투사체의 비주얼 나이아가라 이펙트
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UNiagaraSystem*                             ProjectileVFX;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float                                               VFXScale;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FLinearColor                                    VFXColor;
};

//스킬의 구조. 스킬은 투사체부터 일반 스윕처럼 다양한 구조를 가집니다.
// 이 구조로 공통된 부분과 분기점에 필요한 클래스 타입 및 ENUM 처리를 합니다
UCLASS(BlueprintType)
class UPlayerSkillData : public UDataAsset
{
	GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "System")
    FGameplayTag                                         SkillTag;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "System")
    // 내부 비교용 ID
    FName                                                    SkillID; 

    // UI 출력용 이름
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    FString                                  SkillDisplayName; 

    // 툴팁 or 설명용 -> UI 로 구현할 때 필요한 구역
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    FText                                       SkillDescription; 

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    UTexture2D*                                       SkillIcon;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    UMaterialInterface* CooldownOverlayMaterial;

    //투사체의 비주얼 나이아가라 이펙트
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Visual|Body")
    TArray<FSkillVFXInfo>                               ProjectileVFXs;
    
    //투사체의 비주얼 나이아가라 이펙트
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Visual|Muzzle")
    UNiagaraSystem* MuzzleVFX;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Visual|Muzzle")
    float                                               MuzzleScale;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Visual|Muzzle")
    FLinearColor                                    MuzzleColor;

    //발사 사운드
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Audio")
    USoundBase*                         ProjectileFireSound;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Audio")
    USoundBase*                          ProjectileHitSound;

    // 여러 이펙트를 담는 배열
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|GameplayEffect")
    TArray<FSkillEffectInfo>                  SkillEffects;

    // 스킬 어빌리티 클래스 = GA 클래스 포인터
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    TSubclassOf<UGameplayAbility> SkillAbilityClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //스킬 발사 타입 
    ESkillType                                          SkillType;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //스킬 쿨다운
    float                                                 Cooldown;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //스킬 생명 주기 (시간지나면 사라짐)
    float                                                   LifeTime;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //스킬 사용에 필요 태그 조건
    TArray<FGameplayTag>                   RequiredTags;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //스킬 사용을 막는 태그 조건
    TArray<FGameplayTag>                    BlockedTags;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //범위 크기
    float                                               AreaRadius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //투사체 수 
    int32                                         ProjectileCount;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //투사체 클래스
    TSubclassOf<class AProjectileTest> ProjectileClass;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    //여러 발이 나가는 경우 각도
    float                                           SpreadAngle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    // 스킬 업그레이드는 규칙적인 보너스를 제공한다 (추가 기능을 보태어주는 진화를 따로 만들 계획)
    int32                                           UpgradeLevel=1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    int32                                           MaxPierceCount=0;
        
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    int32                                           ChainCount = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    float                                           ChainningRange= 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    float                                           InitialSpeed = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability")
    float                                           MaxSpeed = 1500.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|SecondaryFiresOnHit")
    FGameplayTag                             SecondaryProjectileTag = GAMEPLAYTAG_NOEXIST;

    //투사체 업그레이드 한계 
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           ProjectileCountUpgradeLimit=-1;       

    // 데미지%증가 업그레이드 한계
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           PercentDamageUpgradeCountUpgradeLimit = -1;   

    // 플랫데미지 업그레이드 한계
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           FlatDamageUpgradeCountUpgradeLimit = -1;       

    // 범위 증가 업그레이드 한계
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           AreaRadiusUpgradeLimit = -1;   

    //관통 회수 업그레이드 한계
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           PierceCountUpgradeLimit = -1;           

    // 연쇄 회수 업그레이드 한계
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill|Ability|UpgradeLimiter")
    int32                                           ChainningCountUpgradeLimit = -1;     


};


//개별 스킬들을  전부 모아놓을 데이터 베이스 정의
USTRUCT(BlueprintType)
struct FSkillDataRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere)
    FGameplayTag SkillTag;

    UPROPERTY(EditAnywhere)
    TSoftObjectPtr<UPlayerSkillData> SkillAsset;
};


UENUM(BlueprintType)
enum class EPlayerAnim : uint8
{
    IdleGround,
    IdleAir,
    MoveGround,
    MoveAir,
};


// --------------------------------->
// Author: 현순

// EnemySkill이 사용하는 채널입니다.
// ** 채널 변경 시, 업데이트 필수
constexpr ECollisionChannel EnemySkillChannel = ECC_GameTraceChannel6;

// Specific Enemy Attribute 초기화용 데이터 테이블
class UEnemyAbilityBase;

USTRUCT()
struct FEnemyAbilityData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere)
    float Cooldown;

    UPROPERTY(EditAnywhere)
    TSubclassOf<UEnemyAbilityBase> AbilityClass;
};


USTRUCT(BlueprintType)
struct FEnemyAttributeData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size Factors")
    float Size;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size Factors")
    float NiagaraScale;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FLinearColor Color;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float HP;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float BaseSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float BaseDamage;

    UPROPERTY(EditAnywhere)
    TArray<FEnemyAbilityData> AbilityData;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float AttackRange;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float SkillCoef;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<UNiagaraSystem> BodyEffect;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<UNiagaraSystem> HitEffect;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<UNiagaraSystem> DeathEffect;

        // 경험치 드롭 레이트
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Exp")
    float                                           ExpDropRate = 0.33333f;

    // 경험치 룻 외형 색상
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Exp")
    FLinearColor                                ExpColor = FLinearColor(0.000000f, 0.437956f, 1.000000f, 1.000000f);

    // 경험치 최소
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Exp")
    float                                           ExpMin = 300.0f;

    // 경험치 최대
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Exp")
    float                                           ExpMax = 400.0f;

    // NOTE 승학 추가
    // 뉴트라 드롭 레이트
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Neutra")
    float                                           NeutraDropRate = 0.1f;

    // 뉴트라 최소
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Neutra")
    float                                           NeutraMin = 30.0f;

    // 뉴트라 최대
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop Setup|Neutra")
    float                                           NeutraMax = 50.0f;

};

USTRUCT(BlueprintType)
struct FLevelInfo : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<UWorld> Level;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Thumbnail;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Difficulty;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Description;
};

///////////////////////////////
// [몬스터 스폰 매니저용 데이터 에셋의 하나의 구조]
// Author : 승학
// Date : 2025-07-24
///////////////////////////////

class AEnemyBase;
USTRUCT(BlueprintType)
struct FEnemySpawnInfo
{
    GENERATED_BODY()

    // 스폰할 대상 클래스
    UPROPERTY(EditAnywhere)
    TSubclassOf<AEnemyBase>   EnemyType;

    // 기본 스폰 수량  ->  전체 스폰에 이값을 유지하려고 노력할 것임
    UPROPERTY(EditAnywhere)
    int32                                   BaseSpawnCount;

    // 스폰을 시작할 수 있는 시간
    UPROPERTY(EditAnywhere)
    float                                   SpawnStartTime;

    // 스폰이 멈추게 되는 시간
    UPROPERTY(EditAnywhere)
    float                                   SpawnEndTime;

    // 시간 경과에 스폰량을 증가 시킬 비율
    UPROPERTY(EditAnywhere)
    float                                   ScalingFactor;
};

USTRUCT(BlueprintType)
struct FPhaseSpawnGroup
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere)
    TArray<FEnemySpawnInfo> SpawnInfos;
};


///////////////////////////////
// [몬스터 스폰 매니저가 사용할 단일 데이터 에셋]
// Author : 승학
// Date : 2025-07-24
///////////////////////////////
//UCLASS(BlueprintType)
//class UEnemySpawnAsset : public UDataAsset
//{
//    GENERATED_BODY()
//
//public:
//    // 단일 페이즈 번호에 어떤 적들이 등장할 수 있는지 목록화 함
//    //UPROPERTY(EditAnywhere)
//    //TMap<int32, TArray<FEnemySpawnInfo>>        PhaseSpawnData;
//
//    UPROPERTY(EditAnywhere)
//    TMap<int32, FPhaseSpawnGroup> SinglePhaseSpawns;
//
//};

///////////////////////////////
// [진행 레벨 단계를 표현할 열거형]
// Author : 승학
// Date : 2025-07-23
///////////////////////////////
UENUM(BlueprintType)
enum class ELevelPhaseType : uint8
{
    LevelStart,
    Phase1,
    Phase2,
    Phase3,
    Phase4,
    Failed
};


///////////////////////////////
// [레벨 진행 정보 구조체]
// Author : 승학
// Date : 2025-07-23
///////////////////////////////
USTRUCT(BlueprintType)
struct FLevelPhaseData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition")
    float                                           NextPhaseTriggerTime;                // 트리거 타임스탬프 (예: 0.0f, 15.0f, 30.0f...)

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition")
    ELevelPhaseType                         PhaseType;                       // 현재 트랜지션 단계 열거자

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition|UI Data")
    UTexture*                                   PhaseBackgroundTexture;          // 현재 트랜지션의 배경 텍스처
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition|UI Data")
    FString                                        PhaseTitle;                              // 현재 단계를 표현하는 짧은 텍스트

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition|UI Data")
    FLinearColor                               PhaseColorTheme;                 // 현재 단계 색상 코드 (진행률로 블렌딩할 것 임)

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition|Sound Assets")
    TSoftObjectPtr<USoundBase>      PhaseBGM;                 // 현재 단계 BGM 에셋 (진행률로 블렌딩할 것 임)

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Transition|SpawnPlans")
    FPhaseSpawnGroup                      PhaseSpawnPlan;
};

///////////////////////////////
// [레벨 진행 정보 데이터에셋]
// Author : 승학
// Date : 2025-07-23
///////////////////////////////
UCLASS(BlueprintType)
class ULevelProgressionAsset : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FLevelPhaseData>         PhaseSequence; // 순차적 타임라인

    // TODO (승학) 
    // 트랜지션 데이터 내부로 합쳐서  스폰 데이터에셋 멤버 제거
    //UPROPERTY(EditAnywhere, BlueprintReadOnly)
    //TObjectPtr<UEnemySpawnAsset>    mLevelSpawnInfo;
    
};

///////////////////////////////
// [스킬 업그레이드 시스템에서 사용]
// Author : 승학
// Date : 2025-07-27
///////////////////////////////
// 열거형
// 레벨업 시 리워드의 타입. 업그레이드 또는 새로운 스킬인지 여부를 구분한다.
UENUM()
enum class ERewardType : uint8
{
    Upgrade,
    NewSkill
};

// 스킬 업그레이드의 종류를 구분하는 열거형
UENUM(BlueprintType)
enum class ESkillUpgradeType : uint8
{
    AddProjectile              UMETA(DisplayName = "Add Projectile"),
    DamagePercent           UMETA(DisplayName = "Increase Damage Percent"),
    Damageflat                 UMETA(DisplayName = "Add Flat Damage"),
    ExpandRadius              UMETA(DisplayName = "Expand Radius"),
    AddPierceCount           UMETA(DisplayName = "Add Maximum Pierce Count"),
    AddChainCount            UMETA(DisplayName = "Add Maximum Chain Count"),

    MEMBERCOUNT             UMETA(Hidden)
};

ENUM_RANGE_BY_COUNT(ESkillUpgradeType, ESkillUpgradeType::MEMBERCOUNT)

///////////////////////////////
// [스킬 업그레이드 시스템]
// Description : 업그레이드 단계별 기준 값 = VALUE 매핑, 그리고  UI 출력단 만들기 위한 텍스트 조립기]
// Author : 승학
// Date : 2025-07-27
///////////////////////////////
UCLASS()
class USkillUpgradeDisplayConverter: public UObject
{
    GENERATED_BODY()

public:
    // 전달받은 업그레이드의 EnumIndex 를 가지고 전달받은 float 에 업그레이드 단위당 상승값을 할당한다
    static void GetUpgradeUnitValue(int32 ENumIndex, float &OutValue)
    {
        OutValue = GetUpgradeUnitValue(ENumIndex);
    }

    // 전달받은  업그레이드 EnumIndex 를 가지고 해당 업그레이드의 단위당 추가값을 반환한다
    static float GetUpgradeUnitValue(int32 ENumIndex)
    {
        ESkillUpgradeType Type = static_cast<ESkillUpgradeType>(ENumIndex);

        return GetUpgradeUnitValue(Type);
    }

    // 전달받은 업그레이드 열거형을 가지고 해당 업그레이드의 단위당 추가값을 반환한다
    static float GetUpgradeUnitValue(ESkillUpgradeType Type)
    {
        static const TMap<ESkillUpgradeType, float> SkillUpgradeValueMap = {
            { ESkillUpgradeType::AddProjectile, 1.0f },
            { ESkillUpgradeType::DamagePercent, 0.02f },
            { ESkillUpgradeType::Damageflat, 2.0f },
            { ESkillUpgradeType::ExpandRadius, 0.02f },
            { ESkillUpgradeType::AddPierceCount, 1.0f },
            { ESkillUpgradeType::AddChainCount, 1.0f },
        };

        const float* ValuePtr = SkillUpgradeValueMap.Find(Type);
        return ValuePtr ? *ValuePtr : 0.0f;
    }

    // 전달받은 업그레이드 열거형과 업그레이드 누적값을  UI에 표기하기 위한 FString형태로 변환한다
    static FString ConvertEnumToUpgradeString(ESkillUpgradeType Key, float Value)
    {
        static const TMap<ESkillUpgradeType, FString> SkillUpgradeNameMap = {
            { ESkillUpgradeType::AddProjectile,               TEXT(" 업그레이드 [투사체 추가 +") },
            { ESkillUpgradeType::DamagePercent,            TEXT(" 업그레이드 [데미지 증가 +") },
            { ESkillUpgradeType::Damageflat,                  TEXT(" 업그레이드 [데미지 추가 +") },
            { ESkillUpgradeType::ExpandRadius,               TEXT(" 업그레이드 [투사체 범위 증가 +") },
            { ESkillUpgradeType::AddPierceCount,            TEXT(" 업그레이드 [관통 추가 +") },
            { ESkillUpgradeType::AddChainCount,             TEXT(" 업그레이드 [연쇄 추가 +") },
        };

        FString OutText;
        OutText += SkillUpgradeNameMap.Contains(Key) ? SkillUpgradeNameMap[Key] : TEXT(" 알 수 없는 업그레이드 [");

        switch (Key)
        {
            // 예외 -> 확률인 애들
        case ESkillUpgradeType::DamagePercent:
        case ESkillUpgradeType::ExpandRadius:
            OutText += FString::Printf(TEXT("%0.f%%]"), Value * 100.0f);
            break;

            // 기본은 +숫자 형식
        default:
            OutText += FString::Printf(TEXT("%0.f]"), Value);
            break;
        }

        return OutText;
    }

    // 전달받은 업그레이드 유형 열거형에 매핑되는 업그레이드를 구분하는 태그를 반환한다
    static FGameplayTag ConvertEnumToUpgradeTag(ESkillUpgradeType Key)
    {

        static const TMap<ESkillUpgradeType, FGameplayTag>  SkillUpgradeTagMap = {
            { ESkillUpgradeType::AddProjectile,             TAG_UPGRADE("ProjectileCount") },
            { ESkillUpgradeType::DamagePercent,          TAG_UPGRADE("DamagePercent") },
            { ESkillUpgradeType::Damageflat,                TAG_UPGRADE("DamageFlat") },
            { ESkillUpgradeType::ExpandRadius,             TAG_UPGRADE("ExpandRadius") },
            { ESkillUpgradeType::AddPierceCount,          TAG_UPGRADE("PierceCount") },
            { ESkillUpgradeType::AddChainCount,           TAG_UPGRADE("ChainCount") },
                };

        return SkillUpgradeTagMap.Contains(Key) ? SkillUpgradeTagMap[Key] : GAMEPLAYTAG_NOEXIST;
    }
};

///////////////////////////////
// [업그레이드 선택지를 정의하는 형식]
// Author : 승학
// Date : 2025-07-28
// Note :  이 값을 분석하여 업그레이드 함수 호출 또는 스킬 추가를 호출하며 UI 에서는 이 값으로 출력을 할 것임.
///////////////////////////////
USTRUCT()
struct FSkillUpgradeOption
{
    GENERATED_BODY()

    FText                           DisplayName;                          //--> UI 출력용
    FText                           Description;                            // --> UI 출력용
    ESkillUpgradeType        UpgradeType;                          // --> 구분자
    ERewardType               RewardType;                            // 업그레이드인지 새 스킬인지
    float                            Value;                                    // --> 업그레이드 반영 값
    FGameplayTag             TargetSkillTag;                        // --> 타깃 스킬 구분자
    UPlayerSkillData*         RowSkillData;                           // 혹시 필요할 수 있으니 로우데이터
};


///////////////////////////////
// [업그레이드 값을 묶어서 전달하기 위한 구조]
// Author : 승학
// Date : 2025-07-30
// Note :  이 값을 분석하여 업그레이드 함수 호출 또는 스킬 추가를 호출하며 UI 에서는 이 값으로 출력을 할 것임.
///////////////////////////////
USTRUCT()
struct FSkillUpgradeValues
{
    GENERATED_BODY()

    float                           AddedProjectile = 0.0f;
    float                           AddedFlatDamage = 0.0f;
    float                           AddedDamagePercent = 0.0f;
    float                           AddedRadius = 0.0f;
    float                           AddedPierceCount = 0.0f;
    float                           AddedChainCount = 0.0f;
};


///////////////////////////////
// [STATE 태그를 전투 메시지로 치환하는 매핑]
// Author : 승학
// Date : 2025-07-31
// Note :  태그 전달하면 FCT 로 출력하기 좋은 FString 으로 반환
///////////////////////////////

class FCombatTextUtility 
{

public:
    FCombatTextUtility();

public:
    // State. 로 시작하는 태그들을 인자로 받아 UI 에 출력하기 위한 문자로 매핑하여 반환한다
    static FString ConvertStateTagToMessage(const FGameplayTag& Tag)
    {
        //TODO(승학) 불타는 중 연속 발생이라 1회만 표시되게 수정하기전까지 봉쇄
        /*if (Tag == TAG_STATE("Burn"))
            return TEXT("불타는 중!");
        else */if (Tag == TAG_STATE("Confused"))
            return TEXT("방향감각 상실!");
        //else if (Tag == TAG_STATE("Confusion"))
        //    return TEXT("방향감각 상실!");
        else if (Tag == TAG_STATE("Stunned"))
            return TEXT("기절함!");
        else if (Tag == TAG_STATE("Slow"))
            return TEXT("느려짐!");
        else if (Tag == TAG_STATE("Freeze"))
            return TEXT("빙결당함!");
        else if (Tag == TAG_STATE("Immobilized"))
            return TEXT("이동불가!");

        return TEXT(""); // 매칭되지 않으면 빈 문자열

    }


    // State. 로 시작하는 태그를 인자로 받아 UI에 출력하기 위한 색상 코드를 반환한다
    // ** 태그가 많아져서 TMap 으로 대체합니다
    // *** 런타임 수정불가라 나중에 정 불편하면 데이터에셋화도 고려
        static FLinearColor ConvertStateTagToLinearColor(const FGameplayTag& Tag)
    {
        static const TMap<FGameplayTag, FLinearColor> TagColorMap = {
            // --- State 태그 ---
            { TAG_STATE("Burn"),            FLinearColor(1.0f, 0.067062f, 0.0f, 1.0f) },                     // 주황
            { TAG_STATE("Confused"),     FLinearColor(0.5f, 0.0f, 0.5f, 1.0f) },                              // 보라
            //{ TAG_STATE("Confusion"),    FLinearColor(0.5f, 0.0f, 0.5f, 1.0f) },                              // 보라
            { TAG_STATE("Stunned"),       FLinearColor(1.0f, 1.0f, 0.0f, 1.0f) },                              // 노랑
            { TAG_STATE("Slow"),            FLinearColor(0.0f, 0.5f, 1.0f, 1.0f) },                              // 하늘
            { TAG_STATE("Freeze"),         FLinearColor(0.0f, 0.5f, 1.0f, 1.0f) },                              // 하늘
            { TAG_STATE("Immobilized"), FLinearColor(0.564705f, 0.933333f, 0.564705f, 1.0f) },    // 연두

            // --- Damage 태그 ---
            { TAG_DAMAGE("Physical"),    FLinearColor(0.5f, 0.5f, 0.5f, 1.0f) },                              // 회색
            { TAG_DAMAGE("Fire"),          FLinearColor(1.0f, 0.067062f, 0.0f, 1.0f) },                     // 주황
            { TAG_DAMAGE("Cold"),         FLinearColor(0.0f, 0.5f, 1.0f, 1.0f) },                              // 하늘
            { TAG_DAMAGE("Electric"),    FLinearColor(1.0f, 1.0f, 0.0f, 1.0f) },                              // 노랑
            { TAG_DAMAGE("Chaos"),       FLinearColor(0.5f, 0.0f, 0.5f, 1.0f) },                              // 보라
        };

        if (const FLinearColor* FoundColor = TagColorMap.Find(Tag))
            return *FoundColor;

        // 기본값 (회색조)
        return FLinearColor(0.33333f, 0.33333f, 0.33333f, 1.0f);
    }


};

class FUITextConverter
{

public:
    // 전달받은 int32 값을 단위를 축소 (b/m/k 등) 하고, 
    // // 3단위 마다 자리수 구분기호 ',' 를 포함시킨다
    // 변환된 값을 전달받은 FText 에 할당한다
    static FText ConvertFloatToFormattedText(int32 Value, FText& OutUnitString)
    {
        float IntToFloat = (float)Value;

        return ConvertFloatToFormattedText(IntToFloat, OutUnitString);
    }

    // 전달 받은 float 값의 단위를 축소한다 (b/m/k 등) 
    // 3단위 마다 자리수 구분기호 ',' 를 포함시킨다
    // 이 문자열을 전달받은FText 에 할당한다.
    static FText ConvertFloatToFormattedText(float Value, FText& OutUnitString)
    {
        FString Unit;
        float ReducedValue = Value;

        // 단위 축소
        if (FMath::Abs(Value) >= 1000000000.0f)
        {
            ReducedValue = Value / 1000000000.0f;
            Unit = "b";
        }
        else if (FMath::Abs(Value) >= 1000000.0f)
        {
            ReducedValue = Value / 1000000.0f;
            Unit = "m";
        }
        else if (FMath::Abs(Value) >= 1000.0f)
        {
            ReducedValue = Value / 1000.0f;
            Unit = "k";
        }

        // 소수점 이하가 0인지 확인
        bool bHasFraction = !FMath::IsNearlyEqual(FMath::Frac(ReducedValue), 0.0f);

        // 포맷 생성: 소수점 존재 여부에 따라 다르게 처리
        FString NumberString = bHasFraction
            ? FString::Printf(TEXT("%.1f"), ReducedValue)
            : FString::Printf(TEXT("%.0f"), ReducedValue);

        // 소수점 위치 찾기
        int32 DecimalIndex;
        if (NumberString.FindChar('.', DecimalIndex))
        {
            FString IntegerPart = NumberString.Left(DecimalIndex);
            FString DecimalPart = NumberString.RightChop(DecimalIndex);

            // 쉼표 추가
            for (int32 i = IntegerPart.Len() - 3; i > 0; i -= 3)
            {
                IntegerPart.InsertAt(i, TEXT(","));
            }

            NumberString = IntegerPart + DecimalPart;
        }
        else
        {
            // 정수일 경우에도 쉼표 추가
            for (int32 i = NumberString.Len() - 3; i > 0; i -= 3)
            {
                NumberString.InsertAt(i, TEXT(","));
            }
        }

        OutUnitString = FText::FromString(Unit); 
        return FText::FromString(NumberString);
    }
};

//// 랜덤 스트림 생성
//static FRandomStream MakeSeededStream(UPlayerSkillData* SkillData, int32 OptionIndex, int32 RetryCount)
//{
//    double preciseTime = FPlatformTime::Seconds();
//    int64 pointerSeed = reinterpret_cast<int64>(SkillData) & 0xFFFFFFFF;
//    int64 rawSeed = pointerSeed
//        + (OptionIndex * 73856093LL)
//        + (RetryCount * 62431LL)
//        + static_cast<int64>(preciseTime * 100000);
//    int32 finalSeed = static_cast<int32>(rawSeed & 0x7FFFFFFF);
//    return FRandomStream(finalSeed);
//}
//
//// 업그레이드 한계 검사: limit == -1 이면 무제한
//static bool CheckLimit(int32 Limit, int32 CurrentCount)
//{
//    return (Limit == -1) || (Limit > CurrentCount);
//}


static FLinearColor GetExpColorMatches(float ExpAmount)
{
    if (ExpAmount >= 1000.0f)
    {
        return FLinearColor(1.000000f, 0.065689f, 0.159364f,  1.000000f);
    }

    else if(ExpAmount >= 500.0f)
    {
        return FLinearColor( 0.000000f, 0.511458f,  0.361930f,  1.000000f);
    }

    else
    {
        return FLinearColor(0.0f, 0.437956f, 1.000000f, 1.0f);
    }
}