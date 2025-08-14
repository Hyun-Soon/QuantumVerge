// Filename: Wavelets.h
// Description: Wavelets 몬스터
// Author: 임현순
// Date: 2025-07-10
// Related: EnemyBase

#pragma once

#include "GameInfo.h"
#include "../EnemyBase.h"
#include "Wavelets.generated.h"

// [Class] Wavelets
// Description: Wavelets 몬스터, 한번에 다수 등장, 낮은 체력
UCLASS()
class PROJECTQUANTUMVERGE_API AWavelets : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AWavelets();
	
public:
	virtual void BeginPlay() override;

public:
	const uint8 GetColonyNum() const;
	void SetColonyNum(uint8 ColonyNum);

private:
	// [Var] ColonyNum
	// Description: 추가로 생성되는 개체 수(본인 제외)
	uint8 mColonyNum;
};
