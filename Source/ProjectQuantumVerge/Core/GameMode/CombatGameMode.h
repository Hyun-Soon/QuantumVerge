// Filename: ACombatGameMode.h
// Description: 전투 중 게임모드 클래스를 선언합니다
// Author: 현승학
// Date: 2025-07-08
// Related: GameInfo.h

#pragma once

#include "GameInfo.h"
#include "GameFramework/GameModeBase.h"
#include "CombatGameMode.generated.h"

//전방 선언 -> 투사체 풀링 여기서 마치 싱글턴처럼 관리합니다. 
// 게임모드가 딱히 싱글턴 만들필요없고 라이프사이클도 딱 좋아서
class APlayerProjectilePoolManager;
class AEnemyHPBarPoolManager;
class AFloatingCombatTextPoolManager;
class ULevelTransitionManager;
class ALootExpPoolManager;
class ALootNeutraPoolManager;

// [Class] ACombatGameMode
// Description: 전투가 이루어지는 레벨에서의 게임모드 클래스입니다
// Usage: 이 레벨에서의 디폴트 클래스들을 정의합니다
UCLASS()
class PROJECTQUANTUMVERGE_API ACombatGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	// [Function] (생성자) 	ACombatGameMode();
	// Description: 이 게임모드의 기본 클래스들을 정의합니다.
	ACombatGameMode();
	~ACombatGameMode();
	
public:
	UPROPERTY()
	ULevelTransitionManager*			mLevelTransitionManager = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "LevelTransitionManager|Asset")
	ULevelProgressionAsset*				mProgressionAsset = nullptr;

	UPROPERTY()
	APlayerProjectilePoolManager*	mProjectPoolManager = nullptr;

	UPROPERTY()
	AEnemyHPBarPoolManager*		mEnemyHPBarPoolManager = nullptr;

	UPROPERTY()
	AFloatingCombatTextPoolManager* mFloatingCombatTextPoolManager = nullptr;

	UPROPERTY()
	ALootExpPoolManager*				mLootExpPoolManager = nullptr;

	UPROPERTY()
	ALootNeutraPoolManager*				mLootNeutraPoolManager = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "PoolManager|ProjectileManager")
	TSubclassOf<APlayerProjectilePoolManager> mProjectilePoolManagerClass;

	UPROPERTY(EditDefaultsOnly, Category = "PoolManager|EnemyHPBarManager")
	TSubclassOf<AEnemyHPBarPoolManager> mEnemyHPBarPoolManagerClass;

	UPROPERTY(EditDefaultsOnly, Category = "PoolManager|FCTManager")
	TSubclassOf<AFloatingCombatTextPoolManager> mFloatingCombatTextPoolManagerClass;

	UPROPERTY(EditDefaultsOnly, Category = "PoolManager|LootExpManager")
	TSubclassOf<ALootExpPoolManager> mLootExpPoolManagerClass;

	UPROPERTY(EditDefaultsOnly, Category = "PoolManager|LootNeutraManager")
	TSubclassOf<ALootNeutraPoolManager> mLootNeutraPoolManagerClass;

protected:
	/** Overridable native event for when play begins for this actor. */
	virtual void BeginPlay();

	
public:
	virtual void Tick(float DeltaSeconds);

	/** Transitions to calls BeginPlay on actors. */
	virtual void StartPlay();

public:
	APlayerProjectilePoolManager* GetProjectilePoolManager() const;
	
	AEnemyHPBarPoolManager* GetEnemyHPBarPoolManager() const;
	
	AFloatingCombatTextPoolManager* GetFloatingCombatTextPoolManager() const;
	
	ULevelTransitionManager* GetLevelTransitionManager() const;
	
	ALootExpPoolManager* GetLootExpPoolManager() const;
	
	ALootNeutraPoolManager* GetLootNeutraPoolManager() const;

};
