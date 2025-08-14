// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplaySystem/EnemySpawnManager.h"
#include "LevelTransitionManager.h"
#include "EnemyBase.h"
#include "GameplayHUD.h"
#include "EntropicSingularities.h"

UEnemySpawnManager::UEnemySpawnManager()
{

}

void UEnemySpawnManager::Tick(float DeltaTime)
{
	// 1.  시간 정보 업데이트 (트랜지션 매니저로부터)
	// 지금은 트랜지션 매니저가 자신의 틱에서 여기로 호출함
	/*mLevelTransitionManager->UpdateSpawnManagerProgressInfo(mCurrentPhaseIndex, mCurrentPhaseType, mElapsedTime, mPhaseElapsedTime, mTotalRatio, mPhaseRatio);*/

	// 2. 업데이트 된 값에 기반하여 스폰 시도
	// 너무 자주하지 않도록 딜레이 주기
	if (mElapsedTime - mElapsedTimeLastSpawn >= mSpawnInterval)
	{
		TrySpawnEnemies();
		mElapsedTimeLastSpawn += DeltaTime;
	}
	
}

void UEnemySpawnManager::TrySpawnEnemies()
{
	// 종료된 경우 스폰 실행하지 않음
	const EGameCompletionType CurrentCompletionType = mLevelTransitionManager->GetLevelCompletion();

	switch (CurrentCompletionType)
	{
	case EGameCompletionType::InProgress:
		break;
	case EGameCompletionType::Completed:
	case EGameCompletionType::Failed:
		return;
	}

	// 1. 스폰 해야 할 대상을 받아온다
	// 스폰할 대상을 기술하는 문서를 만들어보자
	const TArray<FEnemySpawnInfo>* ToSpawnEnemyInfos = SelectEnemyToSpawn();

	// 데이터가 잘못되어있거나 현재페이즈 인덱스가 0인데 들어온경우 (아직 초기화 프레임인 경우)
	// 수행하지 않는다.
	if (!ToSpawnEnemyInfos || ToSpawnEnemyInfos->Num() == 0)
		return;

#if WITH_EDITOR
	// 디버그 패널에 출력할 문장 만들기
	FString SpawnPlan;
	int32  SpawnEnemyIndex = 0;
#endif

	// 이 에너미 목록을 돌며 허용된 스폰량, 등을 비교 검사한다
	for (const FEnemySpawnInfo& EnemyInfo : *ToSpawnEnemyInfos)
	{
		// 1. 현재 시간이 이 몬스터의 스폰 정의된 구역 내에 있는지 검사한다
		if (mElapsedTime > EnemyInfo.SpawnEndTime ||
			mElapsedTime < EnemyInfo.SpawnStartTime)
		{
			continue;
		}

		// 2. 스폰 여유 수량이 있는지 비교 검사한다
		const FActiveSpawnCounter& CounterInfo = GetSpawnCounter(mCurrentPhaseIndex, EnemyInfo.EnemyType);

		// 스폰 여유 수량 구하기 = 프로그레션에 스케일링 되는 것 포함함
		float ElapsedRatioPerTargetUnit = FMath::Max(mPhaseRatio, mElapsedTime / EnemyInfo.SpawnEndTime);
		int32 SpawnCountIncludeIncreased = CalculateSpawnCount(EnemyInfo, ElapsedRatioPerTargetUnit);
		int32 RemainSpawnCount = SpawnCountIncludeIncreased - CounterInfo.CurrentCount;

		// DEV.UI 패널에 띄울 몬스터 계획 정보
#if WITH_EDITOR
		++SpawnEnemyIndex;

		// 번호. [몬스터 이름]
		SpawnPlan += FString::Printf(TEXT("     %d. [%s]\n"), SpawnEnemyIndex, *EnemyInfo.EnemyType->GetName());
		//                 계획: %d  ( %d + %d )\n
		SpawnPlan += FString::Printf(TEXT("                 계획: %d\n"), CounterInfo.TargetCount);
		//                 증가: +%d
		SpawnPlan += FString::Printf(TEXT("                 증가: +%d\n"), SpawnCountIncludeIncreased - CounterInfo.TargetCount);
		//             활성화: 35  (70%)
		float spawnpercent = static_cast<float>(CounterInfo.CurrentCount) / static_cast<float>(SpawnCountIncludeIncreased) * 100.0f;
		SpawnPlan += FString::Printf(TEXT("             활성화: %d  (%0.1f%%)\n"), CounterInfo.CurrentCount, spawnpercent);
#endif

		// 여유가 없으면 다음 대상으로 슝
		if (RemainSpawnCount <= 0)
			continue;

		// 여유가 있으면 스폰량만큼 생성.. 흐음.. 딜레이 필요한가? 일단 무조건 생성해보자...
		for (int32 i = 0; i < RemainSpawnCount; ++i)	
		{
			//스폰할 좌표를 생성한다
			FVector SpawnLocation = DetermineSpawnLocationOutsideViewport();

			// 생성한 좌표로 스폰을 한다. (아직은 랜덤, 군집해서 생성할거면 다르게 구현해야 함)
			bool IsSpawnSucceded = SpawnEnemyAtLocation(CounterInfo.EnemyClass, SpawnLocation);

			// 스폰 후 처리를 한다
			if (IsSpawnSucceded)
				NotifyEnemySpawned(mCurrentPhaseIndex, CounterInfo.EnemyClass);
		}
	}

#if WITH_EDITOR
	mDebugString = SpawnPlan;
	if(mGameplayHUD)
		mGameplayHUD->UpdateDevEnemySpawnInfo(mCurrentPhaseIndex, mDebugString);
#endif
}

void UEnemySpawnManager::Initialize(ULevelTransitionManager* TransitionManager, APlayerController* PC, float ScheduledPhaseLength)
{
	checkf(PC, TEXT("APlayerController from ULevelTransitionManager is null. TransitionManager failed to provide a valid asset."));

	checkf(TransitionManager, TEXT("ProgressionAsset is null. TransitionManager failed to provide a valid asset."));

	// 값 초기화
	//    -> Tick 갱신 값들 (트랜지션 매니저로부터 받음)
		mCurrentPhaseType = ELevelPhaseType::LevelStart;
		mCurrentPhaseIndex = 0;
		mElapsedTime = 0.0f;
		mPhaseElapsedTime = 0.0f;
		mTotalRatio = 0.0f;
		mPhaseRatio = 0.0f;

	//    -> 최초 1회 설정 값들 ( 트랜지션 매니저로 부터 전달받옴)
		mScheduledFullTime = 0.0f;
		mScheduledPhase = 0;
		mProgressionAsset = nullptr;
		mLevelTransitionManager = nullptr;
		mPlayerController = nullptr;

	// 1. 컨트롤러 및 트랜지션 매니저 기억
	mPlayerController = PC;
	mLevelTransitionManager = TransitionManager;

	// 프로그래션 데이터 에셋 주소 받아두기
	TransitionManager->GetCurrentProgressionAsset(mProgressionAsset);
	checkf(mProgressionAsset, TEXT("EnemySpawnAsset from ULevelTransitionManager is null. TransitionManager failed to provide a valid asset."));
	
	mScheduledFullTime = ScheduledPhaseLength;
	mScheduledPhase = mProgressionAsset->PhaseSequence.Num();


	// 스폰 계획으로부터 
	// mActiveSpawnCounters  초기화
	// 스폰 매니저만 사용하는 실시간 몬스터 스폰 비교용 구조체 매퍼
	// 2. 트랜지션에 정의된 트랜지션 개수에 일치하도록 몬스터당 스폰 카운터 목록 초기화

	// 에셋의 페이즈 개수 만큼 스폰카운터계획표를 
	// 생성해야 함 ( 단 마지막은 즉시 종료이므로 배제)
	int32 CountSequence = mScheduledPhase;

	if(CountSequence > 0 )
	{
		for (int32 i = 0; i < CountSequence; ++i)
		{
			
			// 한 페이즈의 스폰 정보를 찾는다
			const TArray<FEnemySpawnInfo>& SpawnInfos = mProgressionAsset->PhaseSequence[i].PhaseSpawnPlan.SpawnInfos;

			// 몬스터 스폰정보가 없는 경우 다음 페이즈로 건너뛰기
			if (SpawnInfos.Num() == 0)
				continue;

			// 현재 스폰데이터에셋을 기반으로 스폰 카운터 생성 및 초기화
			FActiveSpawnGroup& PhaseGroup = mActiveSpawnCounters.FindOrAdd(i);

			// 스폰 에셋에 이 페이즈에 정의된 몬스터가 여러개일 수 있으므로 개수만큼 반복으로 생성한다
			for (const FEnemySpawnInfo& SpawnInfo : SpawnInfos)
			{
				FActiveSpawnCounter SpawnCounter;

				SpawnCounter.EnemyClass = SpawnInfo.EnemyType;
				SpawnCounter.CurrentCount = 0.f;
				SpawnCounter.TargetCount = SpawnInfo.BaseSpawnCount;

				PhaseGroup.SpawnCounter.Add(SpawnCounter);
			}
			
			// 카운터 목록 하나 추가
			mActiveSpawnCounters.Add(i, PhaseGroup);
		}
	}

	// 데이터에셋을 읽어와서 에너미 별 스폰 카운터를 배정한다.
}

void UEnemySpawnManager::UpdateTimeFromTransition(int32 CurrentPhaseIndex, ELevelPhaseType CurrentPhaseType, float ElapsedTime, float PhaseElapsedTime, float TotalRatio, float PhaseRatio)
{
	// 전달 받은 값으로 싸그리 업데이트
	mCurrentPhaseIndex = CurrentPhaseIndex;
	mCurrentPhaseType = CurrentPhaseType;
	mElapsedTime = ElapsedTime;
	mPhaseElapsedTime = PhaseElapsedTime;
	mTotalRatio = TotalRatio;
	mPhaseRatio = PhaseRatio;
}

const TArray<FEnemySpawnInfo>* UEnemySpawnManager::SelectEnemyToSpawn()	const
{
	if (mCurrentPhaseIndex == 0)
		return nullptr;

	if (!mProgressionAsset || !mProgressionAsset->PhaseSequence.IsValidIndex(mCurrentPhaseIndex))
		return nullptr;

	const FPhaseSpawnGroup& SpawnGroupRef = mProgressionAsset->PhaseSequence[mCurrentPhaseIndex].PhaseSpawnPlan;

	if (SpawnGroupRef.SpawnInfos.Num() == 0)
		return nullptr;

	return &SpawnGroupRef.SpawnInfos;

}

FVector UEnemySpawnManager::DetermineSpawnLocationOutsideViewport()
{
	if (!mPlayerController)
		return FVector::ZeroVector;

	APawn* PlayerPawn = mPlayerController->GetPawn();
	if (!PlayerPawn)
		return FVector::ZeroVector;

	FVector Origin = PlayerPawn->GetActorLocation();
	FVector SpawnLocation = Origin;
	bool bLocationIsVisible = true;

	// 최대 시도 횟수 설정
	const int32 MaxAttempts = 10;
	int32 AttemptCount = 0;

	while (bLocationIsVisible && AttemptCount < MaxAttempts)
	{
		AttemptCount++;

		// 랜덤 방향 (XY)
		float AngleRad = FMath::RandRange(0.f, 2.f * PI);
		FVector2D Direction(FMath::Cos(AngleRad), FMath::Sin(AngleRad));
		Direction.Normalize();

		// 거리 설정
		float SpawnDistance = FMath::RandRange(mSpawnRadius * 0.8f, mSpawnRadius * 1.2f);
		FVector2D Offset = Direction * SpawnDistance;

		// 위치 계산
		SpawnLocation = FVector(Origin.X + Offset.X, Origin.Y + Offset.Y, Origin.Z);

		// 화면 안에 보이는지 체크
		FVector2D ScreenPosition;
		bLocationIsVisible = mPlayerController->ProjectWorldLocationToScreen(SpawnLocation, ScreenPosition);

		// 만약 Viewport 범위 밖이라면 bLocationIsVisible = false 로 설정해도 됨
		int32 ViewportX, ViewportY;
		mPlayerController->GetViewportSize(ViewportX, ViewportY);
		if (ScreenPosition.X < 0 || ScreenPosition.X > ViewportX || ScreenPosition.Y < 0 || ScreenPosition.Y > ViewportY)
		{
			bLocationIsVisible = false; // 이 좌표는 Viewport 밖이다
		}
	}

	return SpawnLocation;

}

int32 UEnemySpawnManager::CalculateSpawnCount(const FEnemySpawnInfo& Info, float PhaseRatio)
{
	// 기본 수량에 경과율에 따라 추가되는 양 계산 (ScalingFactor 에 결정됨)
	int32 AdditionalAmount = FMath::RoundToInt(PhaseRatio * Info.ScalingFactor * Info.BaseSpawnCount);

	int32 AdjustedCount = Info.BaseSpawnCount + AdditionalAmount;

	return AdjustedCount;

}

bool UEnemySpawnManager::SpawnEnemyAtLocation(TSubclassOf<AEnemyBase> EnemyClass, const FVector& Location)
{
	// 대여 반납이면 대여후 이 포지션으로 이동하고 초기화필요

	// 스폰이면 그냥 스폰  --> 일단 몬스터는 아직 풀링 시스템 안했으므로 이걸로 가즈아아아...
	UWorld* World = GetWorld();
	if (!World || !EnemyClass)
		return false;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;


	//스폰한다 
	AEnemyBase* SpawnedEnemy = World->SpawnActor<AEnemyBase>(EnemyClass, Location, FRotator::ZeroRotator, SpawnParams);

	// 에너미가 어떤 페이즈에서 소환된건지 기억하게 한다
	// 이 에너미가 제거 시, 이 정보를 사용해서 (키값이기 떄문에..) 데이터를 찾아서 카운트 감소시킬 것이다
	SpawnedEnemy->SetPhaseNumberSpawned(mCurrentPhaseIndex);

	return SpawnedEnemy != nullptr;

}

const FActiveSpawnCounter& UEnemySpawnManager::GetSpawnCounter(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass) const
{
	// 현재 페이즈 인덱스에 해당하는 랩퍼 찾기 
	const FActiveSpawnGroup* Group = mActiveSpawnCounters.Find(PhaseIndex);
	check(Group);

	const TArray<FActiveSpawnCounter>& SpawnCounters = Group->SpawnCounter;

	// 현재 페이즈 인덱스의 해당 클래스 찾기 
	const FActiveSpawnCounter* FoundCounter = nullptr;
	for (const FActiveSpawnCounter& Counter : SpawnCounters)
	{
		if (Counter.EnemyClass == EnemyClass)
		{
			FoundCounter = &Counter;
			break;
		}
	}

	check(FoundCounter);

	return *FoundCounter;
}

FActiveSpawnCounter& UEnemySpawnManager::GetSpawnCounter(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass)
{
	FActiveSpawnGroup* Group = mActiveSpawnCounters.Find(PhaseIndex);
	check(Group);

	TArray<FActiveSpawnCounter>& SpawnCounters = Group->SpawnCounter;

	for (FActiveSpawnCounter& Counter : SpawnCounters)
	{
		if (Counter.EnemyClass == EnemyClass)
			return Counter;
	}

	checkNoEntry(); // 못 찾은 경우, 런타임 오류 유도
	return SpawnCounters[0]; // dead code, but required to satisfy compiler
}

void UEnemySpawnManager::NotifyEnemySpawned(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass)
{
	//if (mActiveSpawnCounters.Contains(EnemyClass)) {
	//	mActiveSpawnCounters[EnemyClass].CurrentCount++;


	//}
	FActiveSpawnCounter& Counter = GetSpawnCounter(PhaseIndex, EnemyClass);
	Counter.CurrentCount++;

}

void UEnemySpawnManager::NotifyEnemyDestroyed(int32 PhaseIndex, TSubclassOf<AEnemyBase> EnemyClass)
{
	//if (mActiveSpawnCounters.Contains(EnemyClass)) {
	//	mActiveSpawnCounters[EnemyClass].CurrentCount--;
	//}

	FActiveSpawnCounter& Counter = GetSpawnCounter(PhaseIndex, EnemyClass);
	Counter.CurrentCount--;

	// 처치된 놈이 막 보스고,   아직 제한 시간 내라면  성공 처리
	if (  EnemyClass &&
		EnemyClass->IsChildOf(AEntropicSingularities::StaticClass()) &&
		mElapsedTime < mScheduledFullTime  )
	{
		mLevelTransitionManager->SetLevelCompletion(EGameCompletionType::Completed);
	}

}


// 지금은 디버그 UI 쓰는 중이라 어디서도 호출하고 있지 않음.
void UEnemySpawnManager::DevLogSpawnStatsCurrentPhase()
{
	FString OutString;
	const int32 PhaseIndex = mCurrentPhaseIndex;
	const FActiveSpawnGroup* Group = mActiveSpawnCounters.Find(PhaseIndex);

	if (!Group)
	{
		//UE_LOG(LogTemp, Warning, TEXT("No spawn counters for phase %d"), PhaseIndex);
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("==== Enemy Spawn Stats for Phase %d ===="), PhaseIndex);

	// 데이터에셋에 현재 페이즈에 대한 스폰플랜이 있는지 검사
	const TArray<FEnemySpawnInfo>& SpawnInfos = mProgressionAsset->PhaseSequence[PhaseIndex].PhaseSpawnPlan.SpawnInfos;
	if (SpawnInfos.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No spawn info plan for phase %d"), PhaseIndex);
		return;
	}

	const TArray<FActiveSpawnCounter>& SpawnCounters = Group->SpawnCounter;

	for (const FActiveSpawnCounter& Counter : SpawnCounters)
	{
		// 실제 계획량 계산
		const FEnemySpawnInfo* SpawnInfo = SpawnInfos.FindByPredicate(
			[&](const FEnemySpawnInfo& Info)
			{
				return Info.EnemyType == Counter.EnemyClass;
			});

		int32 TargetCount = Counter.TargetCount;

		if (SpawnInfo)
		{
			TargetCount = CalculateSpawnCount(*SpawnInfo, mPhaseRatio);
		}

		FString EnemyName = Counter.EnemyClass ? Counter.EnemyClass->GetName() : TEXT("Unknown");

		UE_LOG(LogTemp, Log, TEXT(" - %s | Spawned: %d / Target: %d"), *EnemyName, Counter.CurrentCount, TargetCount);
	}

}