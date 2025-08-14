// Filename: Ions.h
// Description: Ions 몬스터
// Author: 임현순
// Date: 2025-07-10
// Related: EnemyBase

#pragma once

#include "GameInfo.h"
#include "../EnemyBase.h"
#include "Ions.generated.h"

// [Class] Wavelets
// Description: Wavelets 몬스터, 한번에 다수 등장, 낮은 체력
UCLASS(BlueprintType)
class PROJECTQUANTUMVERGE_API AIons : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AIons();

protected:
	virtual void BeginPlay() override;

public:
	//debug
	virtual void Tick(float DeltaSeconds) override;

};
