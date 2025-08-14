// Filename: Plasmorphs.h
// Description: Plasmorphs 몬스터
// Author: 임현순
// Date: 2025-07-10
// Related: EnemyBase

#pragma once

#include "GameInfo.h"
#include "../../EnemyBase.h"
#include "Plasmorphs.generated.h"

// [Class] Plasmorphs
// Description: Plasmorphs 몬스터, 보다 넓은 충돌 범위
UCLASS()
class PROJECTQUANTUMVERGE_API APlasmorphs : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	APlasmorphs();

protected:
	virtual void BeginPlay() override;
	
	
};
