// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UI/UserWidgetBase.h"
#include "FLoatingHPBar.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UFLoatingHPBar : public UUserWidgetBase
{
	GENERATED_BODY()
	
public:
	UFLoatingHPBar(const FObjectInitializer& ObjectInitializer);

protected:
	//TObjectPtr<UTextBlock> mNPCName;
	TObjectPtr<UProgressBar> mHPBar;


	// TODO (승학) 
	// 위젯 매니저로 이관시켜서 그쪽에서 호출해서 쓰는것으로 바꿈
	//// 위치 갱신시 필요한 보정값 저장 공간 (최초에만 계산하고 수명 주기 내내 다시는 안함)
	//// 화면 해상도
	//FVector2D					mViewportSize;

	//float							mDifferentRatio;
	//FVector2D					mAdjustOffset;

	//부착할 엑터 기억 (screen 좌표 Tick 에서 갱신하려면 기억해야함)
	TObjectPtr<AActor>						mTrackedActor;
	TObjectPtr<UCanvasPanelSlot>		mCachedSlot;
	FVector2D										mLastDesignPos;
public:
	// 메모리 풀방식 플래그
	// 사용처 -> tick 같은 곳을 지나치게 하여 연산 최적화
	bool								bIsActive = false;
	
protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	void SetNPCName(const FString& NewName);
	void SetHPBar(float HP, float MaxHP);
	void SetVisible(ESlateVisibility VIsibility);
	//void SetCachedSlot(UCanvasPanelSlot* CanvasPanelSlot);

	void InitHPBar( AActor* TargetActor);
	void Destroy();
};
