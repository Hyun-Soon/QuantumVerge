
#include "CombatGameMode.h"

#include "Player/PlayerCharacter.h"
#include "Controllers/GameplayController.h"

#include "Pooling/PlayerProjectilePoolManager.h"
#include "Pooling/EnemyHPBarPoolManager.h"
#include "Pooling/FloatingCombatTextPoolManager.h"
#include "Pooling/LootExpPoolManager.h"

#include "GameplaySystem/LevelTransitionManager.h"

// Filename: ACombatGameMode.cpp
// Description: 전투 중 게임모드 클래스를 정의합니다
// Author: 현승학
// Date: 2025-07-08
// Related: GameInfo.h


// [Function] (생성자) 	ACombatGameMode();
// Description: 이 게임모드의 기본 클래스들을 정의합니다.
ACombatGameMode::ACombatGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultPawnClass = APlayerCharacter::StaticClass();
	PlayerControllerClass = AGameplayController::StaticClass();
}

ACombatGameMode::~ACombatGameMode()
{
}

// [Function] (엔진재정의) 	BeginPlay();
// Description: 이 단계에서 플레이어 투사체를 위한 메모리 풀링을 해둡니다
void ACombatGameMode::BeginPlay()
{
	Super::BeginPlay();
	// BeginPlay에서 생성 후 할당:

	//아래 풀을 쓰려면 이 게임모드를 상속한 블루프린트로 해야함.
	if (mProjectilePoolManagerClass)
	{
		mProjectPoolManager = GetWorld()->SpawnActor<APlayerProjectilePoolManager>(mProjectilePoolManagerClass);
		ensureMsgf(mProjectPoolManager, TEXT("Failed to create Projectile Pool Manager! Ensure it"));
	}
	else
		UE_LOG(LogTemp, Error, TEXT("ACombatGameMode :: ProjectilePoolManagerClass is not set!"));

	if (mEnemyHPBarPoolManagerClass)
	{
		mEnemyHPBarPoolManager = GetWorld()->SpawnActor<AEnemyHPBarPoolManager>(mEnemyHPBarPoolManagerClass);
		ensureMsgf(mEnemyHPBarPoolManager, TEXT("Failed to create EnemyHPBar Pool Manager! Ensure it"));
	}
	else
		UE_LOG(LogTemp, Error, TEXT("ACombatGameMode :: EnemyHPBarPoolManagerClass is not set!"));

	if (mFloatingCombatTextPoolManagerClass)
	{
		mFloatingCombatTextPoolManager = GetWorld()->SpawnActor<AFloatingCombatTextPoolManager>(mFloatingCombatTextPoolManagerClass);
		ensureMsgf(mFloatingCombatTextPoolManager, TEXT("Failed to create AFloatingCombatTextPoolManager! Ensure it"));
	}
	else
		UE_LOG(LogTemp, Error, TEXT("ACombatGameMode :: AFloatingCombatTextPoolManager is not set!"));

	if (mLootExpPoolManagerClass)
	{
		mLootExpPoolManager = GetWorld()->SpawnActor<ALootExpPoolManager>(mLootExpPoolManagerClass);
		ensureMsgf(mLootExpPoolManager, TEXT("Failed to create LootExpPoolManager! Ensure it"));
	}
	else
		UE_LOG(LogTemp, Error, TEXT("ACombatGameMode :: LootExpPoolManager is not set!"));

	if (mLootNeutraPoolManagerClass)
	{
		mLootNeutraPoolManager = GetWorld()->SpawnActor<ALootNeutraPoolManager>(mLootNeutraPoolManagerClass);
		ensureMsgf(mLootNeutraPoolManager, TEXT("Failed to create LootExpPoolManager! Ensure it"));
	}
	else
		UE_LOG(LogTemp, Error, TEXT("ACombatGameMode :: LootExpPoolManager is not set!"));
}

void ACombatGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (mLevelTransitionManager)
	{
		mLevelTransitionManager->Tick(DeltaSeconds);
	}
}


void  ACombatGameMode::StartPlay()
{
	Super::StartPlay();

	mLevelTransitionManager = NewObject<ULevelTransitionManager>(this);
	mLevelTransitionManager->Initialize(mProgressionAsset); // 지정된 BP DataAsset
	mLevelTransitionManager->StartLevel();
}

APlayerProjectilePoolManager* ACombatGameMode::GetProjectilePoolManager() const
{
		return mProjectPoolManager;
}

AEnemyHPBarPoolManager* ACombatGameMode::GetEnemyHPBarPoolManager() const
{
		return mEnemyHPBarPoolManager;
}

AFloatingCombatTextPoolManager* ACombatGameMode::GetFloatingCombatTextPoolManager() const
{
	return mFloatingCombatTextPoolManager;
}

ULevelTransitionManager* ACombatGameMode::GetLevelTransitionManager() const
{
	return mLevelTransitionManager;
}

ALootExpPoolManager* ACombatGameMode::GetLootExpPoolManager() const
{
	return mLootExpPoolManager;
}

ALootNeutraPoolManager* ACombatGameMode::GetLootNeutraPoolManager() const
{
	return mLootNeutraPoolManager;
}

