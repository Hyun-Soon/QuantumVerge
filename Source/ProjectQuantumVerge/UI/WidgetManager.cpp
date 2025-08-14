// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetManager.h"

//싱글턴 mInst 초기화
CWidgetManager* CWidgetManager::mInst = nullptr;

CWidgetManager::CWidgetManager()
{
}

CWidgetManager::~CWidgetManager()
{
}

void CWidgetManager::UpdateResizeFactor()
{
	FVector2D NewSize;
	GEngine->GameViewport->GetViewportSize(NewSize);

	if (!NewSize.Equals(mViewportSize))
	{
		//1. 뷰포트 크기 구하기
		FVector2D		ViewportSize;
		GEngine->GameViewport->GetViewportSize(ViewportSize);

		mViewportSize = ViewportSize;

		//2. UI : 뷰포트 상대 비율 구하기 
		// 이 위젯이 생성되는 대상  UI 는 1920 / 1080 의 크기박스이기 때문에 아래의 값을 사용한다
		mDifferentRatio = FMath::Min(mViewportSize.X / 1920.0f, mViewportSize.Y / 1080.0f);

		//상대 차이를 보정할 오프셋 계산
		mAdjustOffset = (mViewportSize - FVector2D(1920, 1080) * mDifferentRatio) * 0.5f;

		UE_LOG(LogTemp, Warning, TEXT("UpdateResizeFactor Called from HandleViewportResized !"));
	}
}

void CWidgetManager::UpdateResizeFactor(FVector2D& ViewportSize, float& DifferentRatio, FVector2D& AdjustOffset)
{
	UpdateResizeFactor();
	GetResizeFactor(ViewportSize, DifferentRatio, AdjustOffset);
}

void CWidgetManager::GetResizeFactor(FVector2D& ViewportSize, float& DifferentRatio, FVector2D& AdjustOffset)
{
	ViewportSize = mViewportSize;
	DifferentRatio = mDifferentRatio;
	AdjustOffset = mAdjustOffset;
}

FVector2D CWidgetManager::WorldToDesignScreen(AActor* TargetActor, float YOffset)
{
	if (!TargetActor)
		return FVector2D::ZeroVector;

	APlayerController* PC = UGameplayStatics::GetPlayerController(TargetActor->GetWorld(), 0);
	if (!PC)
		return FVector2D::ZeroVector;

	FVector2D ScreenPos;
	bool bProjected = UGameplayStatics::ProjectWorldToScreen(PC, TargetActor->GetActorLocation(), ScreenPos, false);

	if (!bProjected)
		return FVector2D::ZeroVector;

	// 보정 후 디자인 좌표로 변환
	FVector2D DesignPos = (ScreenPos - mAdjustOffset) / mDifferentRatio;
	//DesignPos.Y -= YOffset;
	DesignPos.Y -= YOffset / mDifferentRatio;

	/*UE_LOG(LogTemp, Warning, TEXT("ScreenPos: %s | AdjustOffset: %s | Ratio: %f | Result: %s"),
		*ScreenPos.ToString(), *mAdjustOffset.ToString(), mDifferentRatio, *DesignPos.ToString());*/

	return DesignPos;
}


void CWidgetManager::AddWidget(const FString& Name, UUserWidgetBase* Widget)
{
	//이미 해당 위젯이 있는경우 추가하지 않는다
	if (mWidgetMap.Contains(Name))
	{
		//UE_LOG(LogTemp, Warning, TEXT("Widget with name %s already exists."), *Name);
		return;
	}

	//위젯을 멤버 TMap에 추가한다
	mWidgetMap.Add(Name, Widget);
}

void CWidgetManager::DeleteWidget(const FString& Name)
{
	//해당 위젯이 없는경우 제거를 시도하지 않는다
	if (!mWidgetMap.Contains(Name))
	{
		//UE_LOG(LogTemp, Warning, TEXT("Widget with name %s not exists."), *Name);
		return;
	}

	//위젯을 멤버 TMap에서 제거한다
	mWidgetMap.Remove(Name);
}