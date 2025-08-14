// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UserWidgetBase.h"
/**
 *
 */
class PROJECTQUANTUMVERGE_API CWidgetManager	
{
private:
	CWidgetManager();
	~CWidgetManager();

private:
	static CWidgetManager* mInst;

private:
	TMap<FString, TObjectPtr<UUserWidgetBase>> mWidgetMap;

public:
	FVector2D               mViewportSize;
	float                       mDifferentRatio = 1.0f;
	FVector2D               mAdjustOffset;

	void UpdateResizeFactor();
	void UpdateResizeFactor(FVector2D& ViewportSize, float& DifferentRatio, FVector2D& AdjustOffset);
	void GetResizeFactor(FVector2D& ViewportSize, float& DifferentRatio, FVector2D& AdjustOffset);
	//좌표 변환
	FVector2D WorldToDesignScreen(AActor* TargetActor, float YOffset);

public:
	void AddWidget(const FString& Name, UUserWidgetBase* Widget);
	void DeleteWidget(const FString& Name);
	template <typename T>
	T* FindWidget(const FString& Name)
	{
		return Cast<T>(mWidgetMap.FindRef(Name));
	}

public:
	static CWidgetManager* GetInst()
	{
		if (!mInst)
			mInst = new CWidgetManager;

		return mInst;
	}

	static void DestroyInst()
	{
		if (mInst)
		{
			delete mInst;
			mInst = nullptr;
		}
	}
};
