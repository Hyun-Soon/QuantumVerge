// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "Components/ArrowComponent.h"
#include "EnemySpawnPoint.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API AEnemySpawnPoint : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemySpawnPoint();

protected:
	//가장 기본적인 루트컴포넌트를 들고 있을 포인터이다
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent>		mRoot;

	//스폰하려하는 클래스를 담을 포인터이다
	UPROPERTY(EditAnywhere)
	TSubclassOf<class AEnemyBase>		mSpawnClass;

	//이 멤버는 스폰시간을 지정한다
	UPROPERTY(EditAnywhere)
	float							mSpawnTime;

	//타이머 관련 기능을 조작할 핸들러이다
	FTimerHandle					mSpawnTimer;

	//스폰시 재생할 파티클시스템이다  !
	//TObjectPtr<UParticleSystem>		mSpawnParticle;

	//스폰시 재생할 파티클시스템이다  !
	TObjectPtr<UNiagaraSystem>		mSpawnParticle;

	//실제 스폰한 몬스터
	class AEnemyBase* mSpawnMonster = nullptr;


	//에디터모드에 있을 경우 처리
#if WITH_EDITORONLY_DATA

	//에디터에서 방향을 볼 수 있도록 생성한 ㄴ컴포넌트이다.
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UArrowComponent>		mArrow;
#endif

public:
	void ClearSpawnMonster();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	void SpawnTimer();
	void SpawnMonster();
};
