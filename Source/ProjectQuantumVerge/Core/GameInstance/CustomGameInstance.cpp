// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameInstance/CustomGameInstance.h"
#include "UI/WidgetManager.h"


UCustomGameInstance::UCustomGameInstance()
{
}

UCustomGameInstance::~UCustomGameInstance()
{
}

void UCustomGameInstance::Init()
{
	Super::Init();

	//싱글톤 위젯매니저 생성
	CWidgetManager::GetInst();

	//FXManager 생성
	//mFXManager = NewObject<UFXManagerSubsystem>(this);
	//if (mFXManager)
	//	mFXManager->InitFX(GetWorld()); //이거 때문일수도? //이거 때문에 메인메뉴 월드랑 묶여서, 같이 정리됐나?

	// 뷰포트 리사이즈 감지 이벤트 
	if (GEngine && GEngine->GameViewport && GEngine->GameViewport->Viewport)
	{
		//GEngine->GameViewport->Viewport->ViewportResizedEvent.AddUObject(this, &UCustomGameInstance::HandleViewportResized);
	}

	//// 게임 설정 UI 변경될 때 호출 이벤트 
	//GEngine->GetGameUserSettings()->OnGameUserSettingsUINeedsUpdate.AddUObject(this, &UCustomGameInstance::HandleSettingsUpdate);

	// DPI 스케일 변경 감지 이벤트
	//FSlateApplication::Get().OnWindowDPIScaleChanged().AddUObject(this, &UCustomGameInstance::HandleDPIScaleChanged);
}

void UCustomGameInstance::HandleViewportResized(FViewport* Viewport, uint32 Int32Param)
{
	if (CWidgetManager::GetInst())
	{
		CWidgetManager::GetInst()->UpdateResizeFactor();
	}
}

//void UCustomGameInstance::HandleDPIScaleChanged(TSharedRef<SWindow> ChangedWindow)
//{
//	//float DPIScale = ChangedWindow->GetDPIScaleFactor();
//	// DPI 기반 UI 보정 처리
//}

// 핸들러가 private 라 쓰려다가 포기 엔진 수정해야 쓸 수 있을 듯
//void UCustomGameInstance::HandleSettingsUpdate()
//{
//}

void UCustomGameInstance::Shutdown()
{
	Super::Shutdown();

	//싱글톤 위젯매니저 제거
	CWidgetManager::DestroyInst();
}

