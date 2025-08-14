// Filename: MainMenuGameMode.h
// Description: 메인메뉴를 위한 게임모드
// Author: 임현순
// Date: 2025-07-18

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MainMenuGameMode.generated.h"

class ULevelTransitionManager;

// [Class] AMainMenuGameMode
// Description: 게임 시작 시 처음 나오는 메인 메뉴 게임모드
// Usage: 이 레벨에서의 디폴트 클래스 정의
UCLASS()
class PROJECTQUANTUMVERGE_API AMainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMainMenuGameMode();

private:
	UPROPERTY()
	ULevelTransitionManager*		mLevelTransitionManager = nullptr;

};
