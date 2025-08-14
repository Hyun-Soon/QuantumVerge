// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuGameMode.h"
#include "Core/Controllers/MainMenuController.h"
//#include "GameVFXSFXManager.h"

AMainMenuGameMode::AMainMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMainMenuController::StaticClass();

	//CGameVFXSFXManager::GetInst();

}
