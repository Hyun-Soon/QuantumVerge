// Filename: GameplayController.h
// Description: 전투 중 플레이어 컨트롤러를 정의하는 클래스
// Author: 현승학
// Date: 2025-07-08
// Related: 

#pragma once

#include "GameInfo.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameplayController.generated.h"

class UGameplayHUD;
class UUIOptions;
class UGameResults;

// [Class] AGameplayController
// Description: 전투가 이루어지는 인스턴스에서 플레이어에게 빙의되는 컨트롤러 클래스입니다
// Usage: 입력 액션과 매핑 컨텍스트를 로드하고  InputAction 들을 바인딩합니다.
UCLASS()
class PROJECTQUANTUMVERGE_API AGameplayController : public APlayerController
{
	GENERATED_BODY()
	
public:
	// [Function] 생성자 AGameplayController
	// Description: 입력 액션을 생성자에서 로드합니다
	AGameplayController();
	
protected:
	// [Var] mIMC
	// Description: 인풋매핑컨텍스트의 주소를 안전하게 받아둘 멤버
	TObjectPtr<UInputMappingContext>		mIMC;
	// [Var] mIAMove
	// Description: 인풋액션 IAMove 의 주소를 안전하게 받아둘 멤버
	TObjectPtr<UInputAction>						mIAMove;
	
	// [Var] mIAPadAim
	// Description: 인풋액션 IAGamepadAim 의 주소를 안전하게 받아둘 멤버
	TObjectPtr<UInputAction>						mIAPadAim;

	TObjectPtr<UInputAction>						mIAOptionsToggle;
	UGameplayHUD*									mHUDWidget = nullptr;
	UUIOptions*											mOptionWidget = nullptr;
	UGameResults*										mResultWidget = nullptr;
	//UCombatStatsContainer*						mCombatStats = nullptr;
	// 
	// =========================
	// >>> Devoloment tool
	// =========================
	TObjectPtr<UInputAction>						mDevKey1;

	TSubclassOf<UUserWidget>					mGameplayHUDClass;
	TSubclassOf<UUserWidget>					mOptionClass;
	TSubclassOf<UGameResults>					mResultClass;

protected:
	void UpdateResizeFactorDelegate(FViewport* Viewport, uint32 UnsignedInt);

public:
	// [Function] IAMoveTriggered
	// Description: 입력 액션 IAMove 에 대한 바인딩 함수.
	// 플레이어 클래스의 이동 함수를 호출합니다. 
	// 이동 할 값을 계산하기 위하여 레퍼런스된 Value 를 그대로 전달합니다.
	void IAMoveTriggered(const FInputActionValue& Value);
	void IAMoveCompleted(const FInputActionValue& Value);
	// [Function] IAGamepadTriggered
	// Description: 입력 액션 IAGamepadAim 에 대한 바인딩 함수.
	// 게임패드의 우측스틱으로 조준하고자 하는 값을 반영합니다
	void IAGamepadAimTriggered(const FInputActionValue& Value);
	void IAOptionsToggleTriggered(const FInputActionValue& Value);


	// =========================
	// >>> Development Handler :: Panel 1 Toggle
	// =========================
	void IADevKey1Started(const FInputActionValue& Value);

protected:
	// [Function] SetupInputComponent
	// Description: 로컬플레이어에게서 강화된인풋로컬서브시스템을 얻고, 매핑컨텍스트를 추가합니다. 
	// 강화된인풋컴포넌트로 변환에 성공하면 입력액션에 함수를 바인딩 합니다
	virtual void SetupInputComponent();

protected:
	virtual void BeginPlay() override;

};
