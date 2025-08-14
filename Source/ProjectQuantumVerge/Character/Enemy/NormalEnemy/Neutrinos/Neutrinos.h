// Filename: Neutrinos.h
// Description: Neutrinos 몬스터
// Author: 임현순
// Date: 2025-07-10
// Related: EnemyBase

#pragma once

#include "GameInfo.h"
#include "../EnemyBase.h"
#include "Neutrinos.generated.h"

// [Class] Neutrinos
// Description: Neutrinos 몬스터, 플레이어 근처 랜덤 위치 이동, 이동 위치 일정 반경 데미지
UCLASS()
class PROJECTQUANTUMVERGE_API ANeutrinos : public AEnemyBase
{
	GENERATED_BODY()

public:
	ANeutrinos();

protected:
	virtual void BeginPlay() override;


};
