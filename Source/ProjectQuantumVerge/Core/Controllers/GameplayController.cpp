// Filename: GameplayController.cpp
// Description: 전투 중 플레이어 컨트롤러를 정의하는 클래스의 정의 구역
// Author: 현승학
// Date: 2025-07-08
// Related:  GameplayController.h

#include "GameplayController.h"

#include "Player/PlayerCharacter.h"

#include "MainMenu/UIOptions.h"
#include "UI/HUD/GameplayHUD.h"
#include "UI/GameResults/GameResults.h"
#include "WidgetManager.h"

#include "Pooling/EnemyHPBarPoolManager.h"
#include "Pooling/FloatingCombatTextPoolManager.h"
#include "Pooling/PlayerProjectilePoolManager.h"
#include "Pooling/LootExpPoolManager.h"
#include "Pooling/LootNeutraPoolManager.h"

#include "GameplaySystem/LevelTransitionManager.h"
#include "GameplaySystem/EnemySpawnManager.h"

// [Function] 생성자 AGameplayController
// Description: 입력매핑컨텍스트와 입력액션을 생성자에서 로드합니다
AGameplayController::AGameplayController()
{
	//입력매핑컨텍스트 로드
	static ConstructorHelpers::FObjectFinder<UInputMappingContext>	IMCAsset(TEXT("/Script/EnhancedInput.InputMappingContext'/Game/Input/IMCGamePlay.IMCGamePlay'"));
	if (IMCAsset.Succeeded())
	mIMC = IMCAsset.Object;

	//입력액션 'IAMove' 로드
	static ConstructorHelpers::FObjectFinder<UInputAction>	IAMove(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IAMove.IAMove'"));
	if (IAMove.Succeeded())
	mIAMove = IAMove.Object;

	//입력액션 'IAControllerAim' 로드
	static ConstructorHelpers::FObjectFinder<UInputAction>	IAPadAim(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IAGamepadAim.IAGamepadAim'"));
	if (IAPadAim.Succeeded())
		mIAPadAim = IAPadAim.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction>	IAOptionsToggle(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IAOptionsToggle.IAOptionsToggle'"));
	if (IAOptionsToggle.Succeeded())
		mIAOptionsToggle = IAOptionsToggle.Object;

	//GameplayHUD 로드
	static ConstructorHelpers::FClassFinder<UUserWidget>	HUDWidget(TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UI/Widgets/UIGameplayHUD.UIGameplayHUD_C'"));
	if (HUDWidget.Succeeded())
		mGameplayHUDClass = HUDWidget.Class;

	//OptionWidget 로드
	static ConstructorHelpers::FClassFinder<UUserWidget>	OptionWidgetAsset(TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UI/Widgets/MainMenu/UIOptionsWidget.UIOptionsWidget_C'"));
	if (OptionWidgetAsset.Succeeded())
		mOptionClass = OptionWidgetAsset.Class;

	//Result 위젯 로드
	static ConstructorHelpers::FClassFinder<UGameResults> ScoreBoardWidget(TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UI/Widgets/GameResults/UIGameResults.UIGameResults_C'"));
	if (ScoreBoardWidget.Succeeded())
		mResultClass = ScoreBoardWidget.Class;

	static ConstructorHelpers::FObjectFinder<UInputAction> IADevTool(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IADevToggle.IADevToggle'"));
	if (IADevTool.Succeeded())
		mDevKey1 = IADevTool.Object;
}

void AGameplayController::UpdateResizeFactorDelegate(FViewport* Viewport, uint32 UnsignedInt)
{
	CWidgetManager::GetInst()->UpdateResizeFactor();
}


// [Function] IAMoveTriggered
// Description: 입력 액션 IAMove 에 대한 바인딩 함수.
// 플레이어 클래스의 이동 함수를 호출합니다. 
// 이동 할 값을 계산하기 위하여 레퍼런스된 Value 를 그대로 전달합니다.
void AGameplayController::IAMoveTriggered(const FInputActionValue& Value)
{
	//UE_LOG(LogTemp, Warning, TEXT("AGameplayController :: IAMoveTriggered Called!"));

	if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetPawn()))
	{
		PC->MoveCharacterByInput(Value);
	}
}

void AGameplayController::IAMoveCompleted(const FInputActionValue& Value)
{
	//UE_LOG(LogTemp, Warning, TEXT("AGameplayController :: IAMoveTriggered Called!"));

	if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetPawn()))
	{
		PC->StopMovingInput(Value);
	}
}

void AGameplayController::IAGamepadAimTriggered(const FInputActionValue& Value)
{
	if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetPawn()))
	{
		PC->AimByGamepadInput(Value);
	}
}

void AGameplayController::IAOptionsToggleTriggered(const FInputActionValue& Value)
{
	mHUDWidget->ToggleOptionBox();
}

void AGameplayController::IADevKey1Started(const FInputActionValue& Value)
{
	if (UGameplayHUD* HUD = CWidgetManager::GetInst()->FindWidget<UGameplayHUD>(TEXT("GameplayHUD")))
	{
		UE_LOG(LogTemp, Warning, TEXT("IADevKey :: Entered"));
		HUD->ToggleDevPanel1();
	}
}

// [Function] SetupInputComponent
// Description: 로컬플레이어에게서 강화된인풋로컬서브시스템을 얻고, 매핑컨텍스트를 추가합니다. 
// 강화된인풋컴포넌트로 변환에 성공하면 입력액션에 함수를 바인딩 합니다
void AGameplayController::SetupInputComponent()
{
	Super::SetupInputComponent();

	//로컬 플레이어로부터 강화된인풋로컬서브시스템 얻기
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			//예외 처리 :: 매핑컨텍스트 생성자에서 로드 못한 경우 종료
			if (!mIMC)
			{
				UE_LOG(LogTemp, Warning, TEXT("AGameplayController :: key binding interrupted :: Mapping Context not loaded!!"));
				return;
			}
			//매핑컨텍스트를 추가합니다
			Subsystem->AddMappingContext(mIMC, 0);
		}
	}

	//강화된 인풋 컴포넌트를 얻는데 성공한다면  입력에 함수를 바인딩합니다 
	//폰이 존재한다면 이 시점에 빙의가 되었을 것이고 InputComponent 가 레지스터 (마련) 됩니다.
	// InputComponent 가 준비되지 않은 경우 바인딩에 실패합니다
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		//이동키를 바인딩합니다
		EIC->BindAction(mIAMove, ETriggerEvent::Triggered, this, &AGameplayController::IAMoveTriggered);

		//이동키 중단 시,
		EIC->BindAction(mIAMove, ETriggerEvent::Completed, this, &AGameplayController::IAMoveCompleted);

		//게임패드 에임키를 바인딩합니다
		EIC->BindAction(mIAPadAim, ETriggerEvent::Triggered, this, &AGameplayController::IAGamepadAimTriggered);

		//게임 옵션창 토글키를 바인딩합니다
		FEnhancedInputActionEventBinding& OptionKeyBinding = EIC->BindAction(mIAOptionsToggle, ETriggerEvent::Started, this, &AGameplayController::IAOptionsToggleTriggered);


		//개발자패널 키를 바인딩하기
		EIC->BindAction(mDevKey1, ETriggerEvent::Started, this, &AGameplayController::IADevKey1Started);
	}
}

void AGameplayController::BeginPlay()
{
	Super::BeginPlay();

	// 마우스 커서 항상 보이기
	bShowMouseCursor = true;

	//커서가 화면 내에서 자유롭게 움직일 수 있도록 설정
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;


	//GameplayHUD 위젯 출력
	if (!mGameplayHUDClass)
		return;

	UGameplayHUD* HUDWidget = CreateWidget<UGameplayHUD>(this, mGameplayHUDClass);
	//UUIOptions* Option = CreateWidget<UUIOptions>(this, mOptionClass);
	UGameResults* ScoreBoard = CreateWidget<UGameResults>(this, mResultClass);

	HUDWidget->AddToViewport(8);
	//Option->SetVisibility(ESlateVisibility::Collapsed);
	//Option->AddToViewport();

	ScoreBoard->SetVisibility(ESlateVisibility::Collapsed);
	ScoreBoard->AddToViewport();

	mHUDWidget = HUDWidget;
	mResultWidget = ScoreBoard;

	//hs
	//mOptionWidget = Option;
	//마우스 모드 설정
	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(mHUDWidget->TakeWidget());
	mHUDWidget->SetIsFocusable(true);
	SetInputMode(InputMode);


	//HUD 위젯 주소 HPBar 풀 매니저에 전달
	AEnemyHPBarPoolManager::GetHPBarPool(GetWorld())->SetHUDWidget(HUDWidget);

	//HUD 위젯 주소 FCT 풀 매니저에 전달
	AFloatingCombatTextPoolManager::GetFCTPool(GetWorld())->SetHUDWidget(HUDWidget);

	//HUD 위젯 주소 Projectile Pool Manger 에 전달
	APlayerProjectilePoolManager::GetProjectilePool(GetWorld())->SetHUDWidget(HUDWidget);

	//HUD 위젯 주소 LootExpPoolManager 에 전달
	ALootExpPoolManager::GetPool(GetWorld())->SetHUDWidget(HUDWidget);

	//HUD 위젯 주소 LootNeutraPoolManager 에 전달
	ALootNeutraPoolManager::GetPool(GetWorld())->SetHUDWidget(HUDWidget);

	//HUD 위젯 주소 트랜지션매니저에 전달 -> 1틱 지연 전달
	GetWorld()->GetTimerManager().SetTimerForNextTick([this, HUDWidget]()
		{
			if (auto* LevelTransitionManager = ULevelTransitionManager::GetLevelTransitionManager(GetWorld()))
			{
				LevelTransitionManager->SetHUDWidget(HUDWidget);
				LevelTransitionManager->GetEnemySpawnManager()->SetGameplayHUD(HUDWidget);
			}
			
		});

	CWidgetManager::GetInst()->UpdateResizeFactor();

	GEngine->GameViewport->Viewport->ViewportResizedEvent.AddUObject(this, &AGameplayController::UpdateResizeFactorDelegate);

	//옵션 매핑 키 찾기
	const TArray<FEnhancedActionKeyMapping>& Mappings = mIMC->GetMappings();
	for (const FEnhancedActionKeyMapping& Mapping : Mappings)
	{
		if (Mapping.Action == mIAOptionsToggle)
		{
			mHUDWidget->SetOptionKey(Mapping.Key);
			break;
		}
	}
}