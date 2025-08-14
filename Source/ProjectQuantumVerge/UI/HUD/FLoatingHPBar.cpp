// Fill out your copyright notice in the Description page of Project Settings.


#include "FLoatingHPBar.h"
#include "WidgetManager.h"
#include "Pooling/EnemyHPBarPoolManager.h"

UFLoatingHPBar::UFLoatingHPBar(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	//mWidgetName = TEXT("FLoatingHPBar");

}

void UFLoatingHPBar::NativeOnInitialized()
{
	Super::NativeOnInitialized();


	//UI 에서 요소들의 주소를 가져온다
	//mNPCName = Cast<UTextBlock>(GetWidgetFromName(TEXT("NPCName")));
	mHPBar = Cast<UProgressBar>(GetWidgetFromName(TEXT("HPProgress")));

	//델리게이트 바인딩
}

void UFLoatingHPBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 비활성화면 건너뛰기 위젯풀에 (반환상태)
	if (!bIsActive || !mTrackedActor)
		return;

	// 오프셋을 적용하여 위젯의 위치를 변경
	FVector2D DesignPos = CWidgetManager::GetInst()->WorldToDesignScreen(mTrackedActor, 30.0f);

	if (!DesignPos.Equals(mLastDesignPos, 0.5f)) // 변화 감지
	{
		SetPositionInViewport(DesignPos, false);
		mLastDesignPos = DesignPos;
	}
}

void UFLoatingHPBar::SetNPCName(const FString& NewName)
{
	UE_LOG(LogTemp, Warning, TEXT("NPC : SetNPCName"));
	//mNPCName->SetText(FText::FromString(NewName));
}

void UFLoatingHPBar::SetHPBar(float HP, float MaxHP)
{
	//UE_LOG(TestGame, Warning, TEXT("NPC : SetHPBar"));
	mHPBar->SetPercent(HP / MaxHP);
}

void UFLoatingHPBar::SetVisible(ESlateVisibility VIsibility)
{
	SetVisibility(VIsibility);
	mHPBar->SetVisibility(VIsibility);
}

//void UFLoatingHPBar::SetCachedSlot(UCanvasPanelSlot* CanvasPanelSlot)
//{
//	mCachedSlot = CanvasPanelSlot;
//}

void UFLoatingHPBar::InitHPBar(AActor* TargetActor)
{
	mTrackedActor = TargetActor;
	SetVisibility(ESlateVisibility::HitTestInvisible);
	SetIsEnabled(true);
	bIsActive = true;

	FVector2D InitPos = CWidgetManager::GetInst()->WorldToDesignScreen(TargetActor, 30.0f);
	SetPositionInViewport(InitPos, false);

}

void UFLoatingHPBar::Destroy()
{
	// 사용 중 값 날림
	SetVisibility(ESlateVisibility::Collapsed);
	SetIsEnabled(false);
	mTrackedActor = nullptr;
	bIsActive = false;

	// 이 위젯 풀에 반납
	AEnemyHPBarPoolManager::GetHPBarPool(GetWorld())->DeactivateHPBar(this);
}