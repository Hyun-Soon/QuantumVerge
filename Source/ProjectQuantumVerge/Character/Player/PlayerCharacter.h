// Filename: APlayerCharacter.h
// Description: 전투 중 플레이어를 정의하는 클래스
// Author: 현승학
// Date: 2025-07-08
// Related: GameplayController.h

#pragma once

#include "GameInfo.h"
#include "AttributeSets/PlayerAttributeSet.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class UPlayerLevelManager;
class USkillManagerComponent;
class UPlayerSkillAttributeSet;

// [Class] AGameplayCharacter
// Description: 플레이어의 케릭터를 표현하는 클래스입니다. ACharacter 를 상속하고 있습니다.
// Usage: 케릭터의 볼륨, 메쉬등과 같은 외형을 정의하며 이동 및 액션/스킬 호출과 같은 기초적인 처리를 합니다
UCLASS(Blueprintable)
class PROJECTQUANTUMVERGE_API APlayerCharacter 
	: public ACharacter, 
	public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// [Function] 생성자
	// Description: 플레이어의 메쉬 에셋을 로드하며 여러가지 컴포넌트등을 생성하고 세부 값을 정의합니다
	APlayerCharacter();

public:
	// [Var] mASC
// Description: GAS, 어빌리티시스템컴포넌트를 들고 있을 멤버
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UAbilitySystemComponent> mASC;

protected:
	// [Var] mSpringArm
	// Description: 스프링 암 컴포넌트를 들고 있을 포인터 멤버
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpringArmComponent>		mSpringArm;

	// [Var] mCamera
	// Description: 카메라 컴포넌트를 들고 있을 포인터 멤버
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCameraComponent>			mCamera;

	// [Var] mAttribute
	// Description: GAS, HP등의 어트리뷰트구조
	TObjectPtr<UPlayerAttributeSet>		mAttribute;

	// [Var] mSkillAttribute
	// Description: 스킬 업그레이드를 담당하는 어트리뷰트 구조
	TObjectPtr<UPlayerSkillAttributeSet>		mSkillAttribute;

	// [Var] mSkillManager
	// Description: 스킬을 반복 수행시켜주는 매니저 스킬과 관련된 GA 및 GE 처리가 모두 여기서부터 출발해서 구현된다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skills")
	TObjectPtr<USkillManagerComponent> mSkillManager;

	// [Var] mSkillManager
	// Description: 스킬을 반복 수행시켜주는 매니저 스킬과 관련된 GA 및 GE 처리가 모두 여기서부터 출발해서 구현된다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	TObjectPtr<UPlayerLevelManager> mLevelManager;

	// 애님 인스턴스 인스턴스를 들고있게 하기위한 클래스
	class UPlayerAnimInstance*			mAnimInst	=	nullptr;

public:
	//나이아가라 컴포넌트 :: 플레이어 위치에 파티클을 재생시키고자 할때 유용합니다
	UPROPERTY(EditAnywhere, Category = "VFX")
	TObjectPtr<UNiagaraComponent>		mNiagaraComponent;
	// [Var] mLevelUpVFX
	// Description: 레벨업 VFX   나중에 큐로 옮기면 지우긴 합니다
	UPROPERTY(EditAnywhere, Category = "VFX")
	TObjectPtr<UNiagaraSystem>				 mLevelUpVFX;

	UPROPERTY(EditAnywhere, Category = "SFX")
	TObjectPtr<USoundBase>					mLevelUpSFX;

	//플레이어를 따라다니는 바닥 (이펙트 여기서 재생)
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent>					mFollowingFloor;
public:
	void PlayLevelUpVFX();

private:
	bool			bBlockMouseAim = false;

protected:
	void OnFreezeTagChanged(const FGameplayTag Tag, int32 NewCount);
	
public:
	/*
	* [Function] MoveCharacterByInput
	* Description:
	*   IAMoveTriggered 로부터 호출됩니다
	*   플레이어를 Value 값에 기반하여 이동시킵니다.
	*   Value 는 Vector2D 로 형변환 하여  X, 와 Y 축으로 재해석되며 이동 방향으로 출력됩니다   */
	void MoveCharacterByInput(const FInputActionValue& Value);
	void StopMovingInput(const FInputActionValue& Value);
	float				mAxisX = 0.0f;
	float 			mAxisY = 0.0f;
	/*
	* [Function] AimByGamepadInput
	* Description:
	*   IAGamepadAim 로부터 호출됩니다
	*   플레이어를 Value 값에 기반하여 이동시킵니다.
	*   Value 는 Vector2D 로 형변환 하여  X, 와 Y 축으로 재해석되며 이동 방향으로 출력됩니다   */
	void AimByGamepadInput(const FInputActionValue& Value);
	
	FTimerHandle			mResetGamepadAimTimer;

	void ResetGamepadAimInput();

	/*
	* [Function] UpdateRotationToMouseCursor
	* Description:
	*   마우스 커서위치로 케릭터를 향하게 해줍니다 (Yaw 회전만)
	*   Tick 에서 이 함수를 호출하며  DeltaTime 을 이용하여 회전을 부드럽게 보간해줍니다
	*/
	void UpdateRotationToMouseCursor(float DeltaTime);

protected:
	void OnBaseSpeedChanged(const FOnAttributeChangeData& Data);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	UFUNCTION(Exec)
	void RefreshSkillCache();
	
	UFUNCTION(Exec)
	void AddSkillByTag(const FString& TagString);

	UFUNCTION(Exec)
	void ReplaceSkillByTag(int32 Index, const FString& TagString);

	UFUNCTION(Exec)
	void RemoveSkillAt(int32 Index);

	UFUNCTION(Exec)
	void StatMemoryPool();

	UFUNCTION(Exec)
	void SetLevelTransition(float TransitionValue);

	UFUNCTION(Exec)
	void SetAutoSpawnEnemy();

	UFUNCTION(Exec)
	void PrintCharacterAttributes();

	UFUNCTION(Exec)
	void DebugSkillUpgrade(const FString& SkillTagString, int32 UpgradeEnumIndex);

	UFUNCTION(Exec)
	void DebugGenerateUpgrade(int32 UpgradeSelectionCount = 3);

	// Getter 
	public:
		virtual UAbilitySystemComponent* GetAbilitySystemComponent() const
		{
			return mASC;
		}

		virtual UPlayerAttributeSet* GetAttributeSet() const
		{
			return mAttribute;
		}

		virtual USkillManagerComponent* GetSkillManagerComponent()	const
		{
			return mSkillManager;
		}
		void SetPlayerAnimInstance(UPlayerAnimInstance* AnimInst)
		{
			mAnimInst = AnimInst;
			if (mAnimInst)
				UE_LOG(LogTemp, Warning, TEXT("Set Player AnimInst Succeeded!"));
		}

		TObjectPtr<USpringArmComponent> GetSpringArmComponent() const
		{
			return mSpringArm;
		}
};
