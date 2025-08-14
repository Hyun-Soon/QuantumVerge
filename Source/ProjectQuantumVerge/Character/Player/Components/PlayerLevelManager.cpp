// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/PlayerLevelManager.h"
#include "PlayerCharacter.h"
#include "Effects/Experience/GameplayEffectExpPickup.h"
#include "Effects/Experience/GameplayEffectLevelUp.h"
#include "CExpCalculator.h"

// Sets default values for this component's properties
UPlayerLevelManager::UPlayerLevelManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;




	// ...
}


// Called when the game starts
void UPlayerLevelManager::BeginPlay()
{
	Super::BeginPlay();

	// 경험치 변동에 델리게이트
	APlayerCharacter* PC = Cast<APlayerCharacter>(GetOwner());
	
	if (!PC)
		return;
	
	if (!PC->mASC)
		return;

	static FGameplayAttribute ExpCurrentAttribute = UPlayerAttributeSet::GetExpCurrentAttribute();

	PC->mASC->GetGameplayAttributeValueChangeDelegate(ExpCurrentAttribute)
		.AddUObject(this,
		&UPlayerLevelManager::OnExpChanged);
	
}

// 승학 
// 틱 안씁니다 -> 해제 해놨음. for 최적화
void UPlayerLevelManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

void UPlayerLevelManager::OnExpChanged(const FOnAttributeChangeData& Data)
{
	// 1. 처리에 필요한 요소들의 주소를 얻어온다 
	APlayerCharacter* PC = Cast<APlayerCharacter>(GetOwner());

	if (!PC)
		return;

	if (!PC->mASC)
		return;

	UAbilitySystemComponent* ASC = PC->mASC;

	UPlayerAttributeSet* Attribute = PC->GetAttributeSet();
	if (!Attribute)
		return;

	// 2. 계산기 클래스로부터 다음레벨 요구경험치를 받아온다 (미리 설정한 방정식에 의해)
	float ExpToNextLevel = CExpCalculator::GetExpNextLevel(Attribute->GetLevel());

	//   잘못된 값 들어올 경우 예외처리
	if (ExpToNextLevel == 0)
	{
		//UE_LOG(LogTemp, Warning, TEXT("UPlayerLevelMawnger :: Getting Exp from calculator failed! (return zero) something wrong!"));
		return;
	}

	// 3. 요구 경험치보다 많이 보유하고 있으면 레벨업을 시킨다.
	float DeltaExp = Data.NewValue - ExpToNextLevel;
	
	if (DeltaExp >= 0)
	{
		//레벨업을 한다
		LevelUp(ASC);
		//UE_LOG(LogTemp, Warning, TEXT("UPlayerLevelManager :: LevelAdded  -------> [%.0f]"), Attribute->GetLevel());
		
		// 레벨 업을 했으면 현재 경험치를 다시 0으로 초기화 한다
		Attribute->SetExpCurrent(0.0f);

		// 4. 레벨업을 하느라 소모하고도 남은 경험치가 있으면 다음 프레임에 다시 보태준다 (콜백 : 틱 안쓰려고)
		if(DeltaExp > 0)
		{
			GetWorld()->GetTimerManager().SetTimerForNextTick(
				FTimerDelegate::CreateLambda([this, ASC, DeltaExp]()
					{
						ApplyDeltaExpToAttribute(ASC, DeltaExp);
					})
			);
		}
	}
	//UE_LOG(LogTemp, Warning, TEXT("UPlayerLevelManager :: DeltaExp [%0.0f]"), DeltaExp);
}

void UPlayerLevelManager::LevelUp(UAbilitySystemComponent* ASC)
{
	//케릭터의 레벨을 올리기 위해 레벨을 올리는 이펙트를 반영한다
	//경험치 이펙트를 넘기기 위한 핸들 구조를 생성합니다
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(UGameplayEffectLevelUp::StaticClass(), 1.0f, ASC->MakeEffectContext());

	//전달할 레벨 및 태그 설정 -> 1 씩 올린다 
	// 더 많은 레벨이 오르는 양을 획득 하더라도 현재 코드 구조상 나머지 값을  반복하면서
	// 이펙트를 호출하기 때문에 자동적으로 모든 레벨이 반영될 것이다.
	SpecHandle.Data.Get()->SetSetByCallerMagnitude(TAG("Data.LevelValue"), 1.0f);

	//게임플레이이펙트로 넘기기
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

	if (APlayerCharacter* PC = Cast<APlayerCharacter>(GetOwner()))
	{
		PC->PlayLevelUpVFX();
	}

}

void UPlayerLevelManager::ApplyDeltaExpToAttribute(UAbilitySystemComponent* ASC, float DeltaExp)
{
	//케릭터의 레벨을 올리기 위해 레벨을 올리는 이펙트를 호출한다
		//경험치 이펙트를 넘기기 위한 핸들 구조를 생성합니다
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(UGameplayEffectExpPickup::StaticClass(), 1.0f, ASC->MakeEffectContext());

	//전달할 경험치 및 태그 설정
	SpecHandle.Data.Get()->SetSetByCallerMagnitude(TAG("Data.ExpValue"), DeltaExp);

	//게임플레이이펙트로 넘기기
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

	//UE_LOG(LogTemp, Warning, TEXT("UPlayerLevelManager :: ApplyDeltaExpToAttribute -> AddExp %0.0f"), DeltaExp);
}