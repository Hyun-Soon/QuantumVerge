// Filename: EnemyBase.h
// Description: 몬스터의 기반이 되는 클래스
// Author: 임현순
// Date: 2025-07-09
// Related: EnemyController

#pragma once

#include "GameInfo.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "AttributeSets/EnemyAttributeSet.h"
#include "EnemyAbilityBase/EnemyAbilityBase.h"
#include "FXManagerSubsystem.h"
#include "EnemyBase.generated.h"

class UGameplayAbility;
class APlayerCharacter;
class UFloatingCombatText;
class UFLoatingHPBar;
class UGameplayHUD;

USTRUCT()
struct FEnemyAbilityInfo
{
	GENERATED_BODY()

	float Cooldown;
	FTimerHandle AbilityTimer;
	TSubclassOf<UEnemyAbilityBase> AbilityClass;
	FGameplayAbilitySpecHandle AbilityHandle;
};

// [Class] AEnemyBase
// Description: 적 몬스터의 기반 클래스
// Usage: 몬스터가 공통적으로 필요한 데이터 및 함수를 저장
UCLASS()
class PROJECTQUANTUMVERGE_API AEnemyBase
	: public APawn
	, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AEnemyBase();

protected:
	void InitEnemy();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent
		, AActor* OtherActor
		, UPrimitiveComponent* OtherComp
		, int32 OtherBodyIndex
		, bool bFromSweep
		, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

protected:

	UDataTable* mEnemyDataTable = nullptr;

	FName mDTKey;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> mSphere;

	TObjectPtr<UFloatingPawnMovement>	mMovement;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UEnemyAttributeSet> mAttributes;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> mASC;

	//UPROPERTY(EditAnywhere, Category = "VFX")
	//TObjectPtr<UNiagaraSystem> mNiagaraSys;

	UPROPERTY(VisibleAnywhere, Category = "VFX")
	TObjectPtr<UNiagaraComponent> mNiagaraComp;

	UPROPERTY(VisibleAnywhere)
	TSubclassOf<UGameplayEffect> mCollisionDamageEffectClass;

	AActor* mCollidingActor = nullptr;

	//UFXManagerSubsystem* mFXManager = nullptr;

	TSoftObjectPtr<UNiagaraSystem> mBodyEffect;
	TSoftObjectPtr<UNiagaraSystem> mHitEffect;
	TSoftObjectPtr<UNiagaraSystem> mDeathEffect;


	// NOTE 승학
	float							mNeutraDropRate = 0.2f;
	float							mExpDropRate = 0.3333333f;
	float							mExpMin = 300.0f;
	float							mExpMax = 400.0f;
	float							mNeutraMin = 30.0f;
	float							mNeutraMax = 50.0f;

//Debug
#if WITH_EDITOR
public:
	FColor mDebugColor;
#endif

protected:
	// [Var] EnemyName
	// Description: Enemy의 이름
	FString mEnemyName;

	// [Var] Target
	// Description: Enemy가 추적할 목표
	UPROPERTY(VisibleAnywhere, Category = "Target")
	TObjectPtr<APlayerCharacter> mTarget;

	// [Var] bIsColliding
	// Description: 충돌 중인지 나타내는 변수
	bool bIsColliding = false;
	AActor*					mOverlappingPlayer;

	// [Var] mCollisionAttackInterval
	// Description: 충돌 사이의 시간 간격
	const float mCollisionAttackInterval = 1.5f;

	// [Var] mTimeSinceLastAttack
	// Description: 마지막 충돌 공격으로부터 지난 시간
	float mTimeSinceLastAttack = 0.0f;

/* ---------------------------------
   ▶ [Spawn Manager Dependencies] Begin
		Author : 승학
   --------------------------------- */
	int32												mPhaseIndexrSpawned;
public:
	void	SetPhaseNumberSpawned(int32 InPhaseIndex)
	{
		mPhaseIndexrSpawned = InPhaseIndex;
	}

	const int32 GetPhaseNumberSpawned()	const
	{
		return mPhaseIndexrSpawned;
	}

/* ---------------------------------
   ▶ [Movement Optimizer] Begin
		Author : 승학
   --------------------------------- */
protected:
	// TODO (승학) 
	// 최적화 방안 에너미 무브먼트 Tick 을 경량화 대체하기위한 타이머 핸들러입니다
	// BeginPlay 시 SetTimer   EndPlay 시 ClearTimer
	FTimerHandle	mTimerMoveTo;
	// 최적화 방안 에너미 무브먼트 Tick 을 경량화 대체하기위한 타이머 호출 함수. 케릭터로 방향을 계산합니다
	void MoveToPlayer();
	// 최적화로 계산한 값을 들고 있기 위한 멤버. FVector 는  24바이트로 매우 가벼움 (메모리 3개 공간)
	FVector				mDirectionToPlayer;
/* ---------------------------------
	◀ [Movement Optimizer] End
	--------------------------------- */



	/* ---------------------------------
	   ▶ [HPBar UI] Begin
			Author : 승학
	   --------------------------------- */
protected:
	UPROPERTY()
	TObjectPtr<UGameplayHUD>		 mGameplayHUDWidget;		// GameplayHUD 주소 받아두고 다시는 찾기 함수를 호출하지 않도록 하기

protected:
	// 메모리 풀에서 대여할 HPBar 주소
	UFLoatingHPBar*						mFloatingHPBar	=	nullptr;				//HPPlate 위젯 클래스
	bool											mShowHPBar = false;

public:
	// TODO (승학) to 현순님 
	// BaseAttributeSet 에서 Effect로 인해 HP값 변동 시 자동으로 넘어옵니다. (어트리뷰트 셋 클래스 생성자 참고)
	// 에너미의 HP 변동을 UI 에 반영합니다. 
	// -> 메모리 풀링(인덱스큐잉) 방식이며 할당된 UI가 없으면 할당하는 기능까지 합니다
	void ActivateOrUpdateHPBar(float HP, float MaxHP);
	// 에너미에게 가해진 실제 데미지를 UI 에 반영합니다. 
	// -> 메모리 풀링(인덱스큐잉) 방식이며 할당된 UI가 없으면 할당하는 기능까지 합니다
	void ActivateOrUpdateFCTWidget(float Damage, FLinearColor DamageColor);
	// 상태이상 출력하는 오버로드
	void ActivateOrUpdateFCTWidget(const FString& AppliedState, FLinearColor TextColor);
/* ---------------------------------
	   ◀ [HPBar UI] End
	--------------------------------- */


/* ---------------------------------
   ▶ [FCT UI] Begin
		Author : 승학
   --------------------------------- */

protected:
	UPROPERTY()
	TArray<UFloatingCombatText*>	mFCTWidgets;						//FCT 위젯 (여러개 보유 가능)
	//int32											mFCTMaxNum = 3;					//FCT 최대 개수
	//int32											mFCTCurrentPosition = 0;

/* ---------------------------------
   ◀ [FCT UI] End
   --------------------------------- */


/* ---------------------------------
   ▶ [AUTO COLOR THEME] Begin
		Author : 승학
   --------------------------------- */
protected:
	// TODO(승학)  to 현순님
	// 색상 테마별로 테스트하려고 스피어(구체) 붙였습니다  우선은 구형으로 다 보게끔 테스트하면서 
	// 머티리얼 색상까지 자기 테마색상으로 콘트롤 하게끔 구현해보려합니다
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent>	mSphereMeshComp;

	// NOTE(승학  to  현순님)
	// 각 객체의 색상 테마를 지정해보려고 만들었습니다 
	// 실험용으로 스피어메쉬를 붙여보고 그 머티리얼의 색상과  
	// 파괴 시 연출할 파티클 색상을 이걸 통해서 템플릿처럼 지정해보는 테스트를 해볼 겁니다
	FLinearColor		mColorTheme = FLinearColor(1, 1, 1, 1);

protected:
	// NOTE(승학  to  현순님)
	// 생성자에서 처리하며 각 객체에 맞는 머티리얼 색으로 바꿔줍니다 (각 몬스터 마다 색상 정의해뒀으니 자동으로 설정합니다)
	virtual void SetDynamicMaterialAndColorTheme();
	//피격 나이아가라이펙트 주소
	/*UNiagaraSystem* mHitVFX;
	UNiagaraSystem* mDeathVFX;*/

public:
	virtual void PlayHitNiagara();
/* ---------------------------------
   ◀ [AUTO COLOR THEME] End
   --------------------------------- */


public:
	template <typename T>
	T* FindInstancedAbility();


	/* ---------------------------------
	   ▶ [FROM HPCHANGE TO DEATH] Begin
			Author : 승학
	   --------------------------------- */
protected:
	// TODO(승학) HP 변동 델리게이트 및 사망 테스트 용 
	// 죽었을때 처리하는 코드 여러번 들어가는걸 방지하기 위해 플래그 만듭니다
	bool					bIsDead = false;
	// TODO(승학) **대체 기능 구현 후 삭제필요
	// 적 스폰포인트 기능 사용 중 필요한 포인터 
	// 나중에 스폰 매니저로 기능을 이관하면 지웁니다 (3주차 목표)
	class AEnemySpawnPoint* mSpawnPoint = nullptr;

	// NOTE(승학)  UI 풀링 시스템 및 GEPOST 완성 확인되는 시점에 지웁니다.
	//void OnHPChanged(const FOnAttributeChangeData& Data);
	
	
	// 이 엑터가 생명력 0 이 된 때에 재생할 비주얼 및 오디오를 구현함
	void PlayDeathAnimation();
	// 루팅 알고리즘을 여기서 구현할 수 있음 (나중에 다른 클래스로 이관도 가능)
	void DropLoot();

protected:
		void OnHPChanged(const  FOnAttributeChangeData& Data);

protected:
	// TODO(승학)
	// 이건 시스템 전체 중지를 위한 태그기반 델리게이트입니다
	void OnFreezeTagChanged(const FGameplayTag Tag, int32 NewCount);

protected:
	bool bIsConfused = false;
	void OnConfusionTagChanged(const FGameplayTag Tag, int32 NewCount);

	// TODO(승학)  
	// State.Dead 태그가 설정되면 자동으로 호출됩니다.
	// 에너미 사망 판정 후 제거전에 할 처리들을 구현합니다
	// 사망판정 후 완전히 제거되기 전에  뭔가 추가적인 처리를 하고자 한다면 여기서 합니다
	// 제거되기 전 까지 콜리전 처리를 임시 비활성화해주고 
	// 다음 스폰포인터 (임시적인 테스트용 스폰포인터 시스템인 경우) 를 작동하게 켜줍니다
	void OnDeath(const FGameplayTag Tag, int32 NewCount);

public:
	// NOTE(승학)  
	// 스폰 포인트 기능
	// Destroy 된 직후 재 스폰 (스폰포인트 시스템)하기 위해서 부모 함수 가져와서 재정의헀습니다
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	// NOTE(승학)  
	// 스폰 포인트 기능
	// SpawnPoint 클래스의 인스턴스 주소를 전달받기 위해서 생성한 함수. 
	// 호출은 SpawnPoint 클래스에서 미리 해두고 각각의 몬스터가 자신의 SpawnPoint 에 접근가능하도록 기억하게 합니다
	void SetSpawnPoint(AEnemySpawnPoint* Point)
	{
		mSpawnPoint = Point;
	}
	/* ---------------------------------
	   ◀ [FROM HPCHANGE TO DEATH] End
	   --------------------------------- */



protected:
	float					mAttackRange = 100.0f;

	//Ability 등록 및 활성화
	void StartEnemyAbilities();

	void ActivateAbilityByIndex(int32 Index);

	//사용중인 특정 Ability 해제
	//사용안할듯
	bool ReleaseEnemyAbility()
	{
		int32 AbilitiesCount = mAbilities.Num();
		for (int32 i = 0; i < AbilitiesCount; ++i)
		{
			UEnemyAbilityBase* Ability = mAbilities[i];
			if (!Ability)
				continue;

			Ability->Release();
			/*
			* 일반 몬스터의 경우 기획상 최대 하나의 Ability
			* 보스도 Ability가 그렇게 많지 않으므로 Array, RemoveAt 사용.
			*/

			mAbilities.RemoveAt(i);
			return true;
		}
		return false;
	}

	//사용중인 Ability 모두 해제
	/*
	* Enemy는 태어나면서 죽을때까지 Ability를 일정시간마다 사용함.
	* Ability Instance를 주기적으로 할당 / 해제 하는 것 보다,
	* Enemy의 생명 주기에 맞춰 한번씩 할당 / 해제 하고 내부에서 Timer 등록하는 것이 효율적.
	*/
	//Enemy와 Ability의 생명주기 맞추기 위한 함수
	//Enemy::EndPlay()에서 반드시 호출
	bool ClearEnemyAbilities()
	{
		int32 AbilitiesCount = mAbilities.Num();
		for (int32 i = 0; i < AbilitiesCount; ++i)
		{
			UEnemyAbilityBase* Ability = mAbilities[i];
			if (!IsValid(Ability))
				return false;

			Ability->Release();
		}
		return true;
	}

public:
	TArray<UEnemyAbilityBase*> mAbilities;

protected:
	TArray<FEnemyAbilityInfo> mAbilityGroups;

public:
	APlayerCharacter* GetTarget() const
	{
		return mTarget;
	}

	FLinearColor GetColorTheme() const
	{
		return mColorTheme;
	}

	UNiagaraComponent* GetNiagaraComponent()
	{
		return mNiagaraComp;
	}
};
