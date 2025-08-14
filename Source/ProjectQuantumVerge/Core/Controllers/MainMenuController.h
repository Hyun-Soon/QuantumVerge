// Filename: MainMenuController.h
// Description: 메인 메뉴에서 사용할 플레이어 컨트롤러
// Author: 임현순
// Date: 2025-07-18
// Related: 

#pragma once

#include "UIInfo.h"
#include "GameFramework/PlayerController.h"
#include "MainMenuController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API AMainMenuController : public APlayerController
{
	GENERATED_BODY()

public:
	AMainMenuController();

private:
	TSubclassOf<UUserWidget>	mMainMenuWidgetClass;
	TObjectPtr<class UUIMainMenu>	mMainMenuWidget;

protected:
	virtual void BeginPlay() override;
	
	
	
	
};
