// Filename: EnemyBase.h
// Description: 몬스터에 빙의하는 컨트롤러
// Author: 임현순
// Date: 2025-07-09
// Related: EnemyBase

#pragma once

#include "EngineMinimal.h"
#include "AIController.h"
#include "EnemyBase.h"
#include "EnemyController.generated.h"

UCLASS()
class PROJECTQUANTUMVERGE_API AEnemyController : public AAIController
{
	GENERATED_BODY()
	
public:
	AEnemyController();

public:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
