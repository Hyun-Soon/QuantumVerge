// Fill out your copyright notice in the Description page of Project Settings.
// Filename: QuestManager.cpp
// Description: 게임 인스턴스,WidgetManager, GameplayHUD 를 생성하고 관리하며, 이를 필요로하는 각 매니저에게 전달하기도 한다.
// Author: 현승학
// Date: 2025-07-08
// Related: 

#pragma once

#include "GameInfo.h"
#include "Engine/GameInstance.h"
#include "FXManagerSubsystem.h"
//#include "GenericPlatform/GenericApplication.h"
#include "CustomGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UCustomGameInstance();
	~UCustomGameInstance();

	/* ---------------------------------
▶ [Dev. Debugging Env.] Begin
			 Author : 승학
--------------------------------- */
	bool							    bIsDebugLinesEnabled = false;				// 디버그 라인 표시 여부
	bool								bAutoSpawnEnemy = true;					// 자동으로 적을 스폰할지 여부		



public:
	virtual void Init();

	// 위젯매니저의 스크린/UI 스케일 요소 갱신 (스크린 변동 이벤트로 바인딩할 것)
	//UFUNCTION()
protected:
	void HandleViewportResized(FViewport* Viewport, uint32 Int32Param);
	//void HandleDPIScaleChanged(TSharedRef<SWindow> ChangedWindow);
	// 핸들러가 private 라 쓰려다가 포기 엔진 수정해야 쓸 수 있을 듯
	//void HandleSettingsUpdate();


public:
	virtual void Shutdown();
	
//protected:
//	UPROPERTY()
//	TObjectPtr<UFXManagerSubsystem> mFXManager;

//public:
//	UFXManagerSubsystem* GetFXManager() const
//	{
//		return mFXManager;
//	}


};
