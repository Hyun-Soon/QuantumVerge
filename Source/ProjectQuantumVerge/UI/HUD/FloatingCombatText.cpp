// Fill out your copyright notice in the Description page of Project Settings.


#include "FloatingCombatText.h"
#include "Core/Utilities/AnimMathUtility.h"
#include "WidgetManager.h"
#include "Pooling/FloatingCombatTextPoolManager.h"

// Fill out your copyright notice in the Description page of Project Settings.


UFloatingCombatText::UFloatingCombatText(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{	
	//상속을 UUserWidget 으로 변경하여 이름 삭제 동적방식이라 필요없음
	//mWidgetName = TEXT("FloatingCombatText");
}

void UFloatingCombatText::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	mDamageText = Cast<UTextBlock>(GetWidgetFromName(TEXT("FCTOutText")));

}

void UFloatingCombatText::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 1. 풀에 반환되었거나  애니메이션이 다 재생된 경우 틱 수행안함
	if (!bIsActive || mElapsedTime >= mLifeTime)
		return;
	
	mElapsedTime += InDeltaTime;

	// 2. 애니메이션 중이면 달라붙어야 할 대상의 위치를 갱신한다
	if (mTrackedActor && IsValid(mTrackedActor))
	{
		FVector2D DesignPos = CWidgetManager::GetInst()->WorldToDesignScreen(mTrackedActor, 30.f);
		mLastScreenPosBeforeEnemyDestroy = DesignPos;
		// ... 실제 UI 위치 갱신도 병행
	}

	// 3 대상 위치 갱신 (최적화된 매니저 함수 사용)
	if (!mLastScreenPosBeforeEnemyDestroy.IsZero())
	{
		// 위치 값 변화 있을 때만 적용
		if (!mLastScreenPosBeforeEnemyDestroy.Equals(mLastPosition))
		{
			// 위치 갱신
			SetPositionInViewport(mLastScreenPosBeforeEnemyDestroy, false);
			// 갱신한 위치 다음 계산을 위해 기억
			mLastPosition = mLastScreenPosBeforeEnemyDestroy;
		}
	}

	// 4. 페이드 아웃 계산 (애니메이션 중량 미세 조절)
	float Alpha = FMath::Clamp(1.0f - (mElapsedTime / mLifeTime), 0.f, 1.f);
	if (!FMath::IsNearlyEqual(Alpha, mLastOpacity))
	{
		SetRenderOpacity(Alpha);
		mLastOpacity = Alpha;
	}

	// 5. Scale 애니메이션 적용 (Overshoot 커브 활용)
	float ScaleAlpha = mElapsedTime / mLifeTime;
	float ScaleFactor = FAnimMathUtility::OvershootFlash(ScaleAlpha, mAnimStrength);
	FVector2D NewScale = FVector2D(ScaleFactor, ScaleFactor);

	if (!NewScale.Equals(mLastScale))
	{
		SetRenderScale(NewScale);
		mLastScale = NewScale;
	}

	// 6. 이동 애니메이션 적용 (EaseOut)
	float SpeedAlpha = FAnimMathUtility::EaseOutExpo(ScaleAlpha);
	FVector2D AnimOffset = mDirection * InDeltaTime * SpeedAlpha;
	SetRenderTranslation(GetRenderTransform().Translation + AnimOffset);
}

// 위젯 풀에서 꺼내서 사용 시 호출하고 처음처럼 초기화 수행함
void UFloatingCombatText::InitFCT(AActor* TargetActor)
{
	// 이 위젯을 다시 사용함을 설정함 
	bIsActive = true;
	SetIsEnabled(true);

	mTrackedActor = TargetActor;
	
	// 이전 애니메이션 값 초기화
	SetRenderOpacity(1.f);										// 페이드 아웃 초기화
	SetRenderScale(FVector2D(1.f, 1.f));					// 크기 초기화
	SetRenderTranslation(FVector2D::ZeroVector);	// 위치 초기화

	// 보기 토글
	SetVisibility(ESlateVisibility::HitTestInvisible);	// Collapsed 해제

	mElapsedTime = 0.f;											// 애니메이션 경과시간 
	mDirection = FVector2D(0, -1.f);						// 진행 방향 초기화 (12시 직각)

	FVector2D InitPos = CWidgetManager::GetInst()->WorldToDesignScreen(TargetActor, 30.0f);
	SetPositionInViewport(InitPos, false);

	// Init 시점에서 Destroy 예약
	FTimerHandle DeferredTimer;
	GetWorld()->GetTimerManager().SetTimer(DeferredTimer, this, &UFloatingCombatText::Destroy, mLifeTime - mElapsedTime, false);

	////UE_LOG(LogTemp, Warning, TEXT("FCT :: SetText Complete,  OutPut Text = %s"), *OutText.ToString());
}

//void UFloatingCombatText::SetCachedSlot(UCanvasPanelSlot* CanvasPanelSlot)
//{
//	mCachedSlot = CanvasPanelSlot;
//}

void UFloatingCombatText::UpdateScreenPosition(const FVector2D& ScreenPos)
{
	mLastScreenPosBeforeEnemyDestroy = ScreenPos;
	SetPositionInViewport(mLastScreenPosBeforeEnemyDestroy);
	// 풀에서 생성시 미리 처리해둠  SetAlignmentInViewport(FVector2D(0.5f, 0.5f)); 
	OriginOffset = FVector2D::ZeroVector;				// 애니메이션 시작점도 함께 저장

}

void UFloatingCombatText::PlayFloatAnimation(float Damage, FLinearColor DamageColor, float AnimStrength)
{
	if (!mDamageText)
		mDamageText = Cast<UTextBlock>(GetWidgetFromName(TEXT("FCTOutText")));

	if (!mDamageText)
		return;

	//데미지량 텍스트에 반영
	mDamageText->SetText(FText::AsNumber(Damage));
	mDamageText->SetColorAndOpacity(DamageColor);

	// 이 위젯 고유의 시드 만들기
	int32 RandSeed = reinterpret_cast<int64>(this) % 997;

	//애니메이션 강도 기억
	mAnimStrength = AnimStrength;

	FRandomStream	Stream(RandSeed);		// 랜덤 시드 독립화
	float RandomAngle = Stream.FRandRange(-30.f, 30.f);
	DirectionUnit = FVector2D(0, -1).GetRotated(RandomAngle).GetSafeNormal();
	OriginOffset = FVector2D(0, 0); // 시작 위치 보정 가능

	//업벡터 기준 +- 30 도 (불꽃이 위로만 튀듯이 ㅋㅋ) 해보자
	float AngleOffsetDeg = Stream.FRandRange(-40.f, 40.f);
	float AngleRadian = FMath::DegreesToRadians(AngleOffsetDeg);   //라디안변환!  끝

	//업벡터 기준점 잡아주기 -> 화면의 위방향
	FVector2D	DirectionBase = FVector2D(0, -1.f);
	//속도 계수 하나 지정해두자
	float SpeedMultiplier = 80.f;
	//실제 방향 
	mDirection = DirectionBase.GetRotated(FMath::RadiansToDegrees(AngleRadian)) * SpeedMultiplier;

	//UE_LOG(LogTemp, Warning, TEXT("FCT :: PlayFloatAnimation Set"));

}

//TODO (승학)   하나로 합칠 것 (안 바쁠때) 일단 바쁘니까 복붙으로 복제함
void UFloatingCombatText::PlayFloatAnimation(const FString& AppliedState, FLinearColor TextColor, float AnimStrength)
{
	if (!mDamageText)
		mDamageText = Cast<UTextBlock>(GetWidgetFromName(TEXT("FCTOutText")));

	if (!mDamageText)
		return;

	//상태이상 텍스트에 반영, 사전 매핑된 색상값 포함
	mDamageText->SetText(FText::FromString(AppliedState));
	mDamageText->SetColorAndOpacity(TextColor);

	//애니메이션 강도 기억
	mAnimStrength = AnimStrength;

	DirectionUnit = FVector2D(0, -1).GetSafeNormal();
	OriginOffset = FVector2D(0, 0); // 시작 위치 보정 가능

	//업벡터 기준점 잡아주기 -> 화면의 위방향
	FVector2D	DirectionBase = FVector2D(0, -1.f);
	//속도 계수 하나 지정해두자
	float SpeedMultiplier = 80.f;
	//실제 방향 
	mDirection = DirectionBase * SpeedMultiplier;

	//UE_LOG(LogTemp, Warning, TEXT("FCT :: PlayFloatAnimation Set"));

}

void UFloatingCombatText::OnTrackedEnemyDestroy()
{
		mTrackedActor = nullptr;
		// 트래킹 위치만 널 처리하여 댕글링포인터 접근 방지 (틱에서 검출 할 것임)
}

void UFloatingCombatText::Destroy()
{
	// 사용 중 값 날림
	SetVisibility(ESlateVisibility::Collapsed);
	SetIsEnabled(false);
	//RemoveFromParent();
	mTrackedActor = nullptr;
	bIsActive = false;
	mLastScreenPosBeforeEnemyDestroy = FVector2D::ZeroVector;

	// 이 위젯 풀에 반납
	AFloatingCombatTextPoolManager::GetFCTPool(GetWorld())->DeactivateFCT(this);
}

void UFloatingCombatText::BeginDestroy()
{
	Super::BeginDestroy();
	//UE_LOG(LogTemp, Warning, TEXT("UFloatingCombatText :: %s destroyed"), *GetName());
}