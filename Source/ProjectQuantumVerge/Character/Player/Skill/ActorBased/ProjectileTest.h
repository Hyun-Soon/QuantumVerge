// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "ProjectileTest.generated.h"

//전방 선언
class USphereComponent;
class UProjectileMovementComponent;
class AEnemyBase;

#define NUM_NIAGARA_COMPONENT  3

UCLASS()
class PROJECTQUANTUMVERGE_API AProjectileTest : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectileTest();

public:
	// [Var] mCollisionArea
	// Description: 오버렙충돌을 만들어낼 크기박스의 주소
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	USphereComponent*						mCollisionArea;

	// [Var] mMovement
	// Description: 이동과관련된 처리를 할 컴포넌트의 주소
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	UProjectileMovementComponent*		 mMovement;

	// [Var] mNiagaraComponent
	// Description: 나이아가라 시스템을 만들어내기 위한 컴포넌트의 주소
//	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	//TArray<UNiagaraComponent*>				mNiagaraComponents;
	UNiagaraComponent*								 mNiagaraComponents[NUM_NIAGARA_COMPONENT];

protected:
	//// [Var] mDamageScale
	//// Description: 데미지 값을 받아두기 위한 공간  --> 스킬데이터로 다 이관함
	//float							mDamage = 0.0f;
	
	/* [Var] mDirection
	 Description: 발사 방향*/
	FVector										mProjectileDirection;

	// [Var] mSourceActor
	// Description: 발사주체
	AActor*										mSourceActor;

	//// [Var] mSkillData
	//// Description: 이펙트 인스턴싱을 Overlap 시점에 처리 하려면 SkillData 를 기억하고 있어야 함
	UPlayerSkillData*						mSkillData;
	
	//관통한 회수를 기억
	int32											mPiecedCount = 0;
	//연쇄한 횟수를 기억
	int32											mChainedCount = 0;
	//연쇄했던 에너미를 기억 -> 같은 녀석에겐 다시 체인하지 않음
	//TArray<AEnemyBase*>		mChainedEnemies;
	TWeakObjectPtr<AEnemyBase> mChainedEnemies[50];

	// 업그레이드 기억
	FSkillUpgradeValues					mCurrentUpgrades;

public:
	// [Function]	
	//		InitProjectile
	// Description: 
	//		발사되는 생성시점에 호출하여 이 투사체를 발동시키는 스킬의 중요정보들을 기억시킵니다(초기화)
	// Parameters:
	//		UPlayerSkillData* SkillData : 이 투사체르 발사하는 스킬의 원본데이터 (이 포인터를 가지고 있는게 매우 중요함)
	//		AActor* Instigator : 이 액터의 소유자로 설정할 포인터
	//		float Magnitude  :  데미지 배율로 스킬데이터의 원본 데미지량에 곱해서 승수로 작용합니다. 디폴트는 1.0 배
	void InitProjectile(UPlayerSkillData* SkillData, AActor* OwnerActor, const FSkillUpgradeValues CurrentUpgrades);

public:
	// NOTE(승학) 메모리 풀 기법 -> 이걸 호출한 this 투사체를 활성화 하는 처리를 합니다
	void ActivateProjectile(UPlayerSkillData* SkillData, AActor* OwnerActor, const FSkillUpgradeValues CurrentUpgrades);
	void DeferredShowProjectile();
	// NOTE(승학) 메모리 풀 기법 -> 이걸 호출한 this 투사체를 비활성화 하는 처리를 합니다
	void DeactivateProjectile();

public:
	// NOTE(승학)  메모리 풀 기법 -> 현재 사용중인 투사체인지 기억시킴
	bool bIsActive = false;
	// NOTE(승학) 메모리 풀 기법 -> 생명주기가 다하면 Deactivate 할 수 있게 하기위한 타이머핸들러
	FTimerHandle		mDeactivateTimer;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex,
		bool bFromSweep, 
		const FHitResult& SweepResult);
	
	void ChangeDirectionAfterChain(AEnemyBase* NewTarget);
};
