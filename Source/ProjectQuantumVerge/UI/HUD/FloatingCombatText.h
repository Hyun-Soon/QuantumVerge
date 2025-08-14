// Fill out your copyright notice in the Description page of Project Settings.
// Filename: FloatingCombatText.h
// Description: 퀘스트의 수락, 진행, 완료를 제어하는 클래스
// Author: 현승학
// Date: 2025-07-19
// Related: UserWidget.h, UIInfo.h

#pragma once

#include "UIInfo.h"
#include "Blueprint/UserWidget.h"
#include "FloatingCombatText.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTQUANTUMVERGE_API UFloatingCombatText : public UUserWidget
{
	GENERATED_BODY()

public:
	UFloatingCombatText(const FObjectInitializer& ObjectInitializer);

protected:
	TObjectPtr<UTextBlock> mDamageText;

	//// 위치 갱신시 필요한 보정값 저장 공간 (최초에만 계산하고 수명 주기 내내 다시는 안함)
	//FVector2D					mViewportSize;
	//float							mDifferentRatio;
	//FVector2D					mAdjustOffset;

	//애니메이션 강도 전달받은거 기억
	float							mAnimStrength = 1.0f;

	//애니메이션 정의
	//이동방향과 속도, 재생시간을 정의한다
	FVector2D					mDirection;
	float							mLifeTime = 0.8f;
	float							mElapsedTime = 0.f;

	//TODO 틱 애니메이션 코드 간결화 중
	FVector2D					mLastScale;
	float							mLastOpacity=1.f;
	FVector2D					mLastPosition;

	//UMG 애니메이션 방식으로 개선
	// // 컴포넌트 선언
	UPROPERTY()
	UCurveFloat* FadeOutCurve;

	UPROPERTY()
	UCurveFloat* ScaleCurve;

	UPROPERTY()
	UCurveFloat* MotionCurve;

	FVector2D OriginOffset;
	FVector2D DirectionUnit;


	//부착할 엑터 기억 (screen 좌표 Tick 에서 갱신하려면 기억해야함)
	TObjectPtr<AActor>						mTrackedActor;
	TObjectPtr<UCanvasPanelSlot>		mCachedSlot;
	FVector2D										mLastScreenPosBeforeEnemyDestroy;


public:
	//메모리 풀방식 통제용 플래그
	//Usage : Tick 과 같은 곳에서 미사용중이면 지나치게 처리 (최적화)
	bool							bIsActive = false;

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	void InitFCT(AActor* TargetActor);
	//void SetCachedSlot(UCanvasPanelSlot* CanvasPanelSlot);
	void UpdateScreenPosition(const FVector2D& NewScreenPosition);
	void PlayFloatAnimation(float Damage, FLinearColor DamageColor, float AnimStrength);
	void PlayFloatAnimation(const FString& AppliedState, FLinearColor TextColor, float AnimStrength);

	void OnTrackedEnemyDestroy();
	void Destroy();

	void BeginDestroy();
};
