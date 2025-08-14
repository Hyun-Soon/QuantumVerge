#include "EnemySizePulseAbility.h"
#include "EnemyBase.h"

UEnemySizePulseAbility::UEnemySizePulseAbility()
{
}

void UEnemySizePulseAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mCooldown = 3.0f;
	UE_LOG(LogTemp, Warning, TEXT("[UEnemySizePulseAbility] ActivateAbility Called"));

	mAngularFrequency = (2 * PI) / mCooldown;

	const UEnemyAttributeSet* AS = Cast<UEnemyAttributeSet>(mOwnerEnemy->GetAbilitySystemComponent()->GetAttributeSet(UEnemyAttributeSet::StaticClass()));
	mInitialRadius = AS->GetRadius();

	GetWorld()->GetTimerManager().SetTimer(mTimerHandle, this, &UEnemySizePulseAbility::UpdateScale, dt, true);
}

void UEnemySizePulseAbility::UpdateScale()
{
	if (!mOwnerEnemy.IsValid())
	{
		Release();
		return;
	}

	//Cooldown : 진동 주기 -> 2Pi / Cooldown
	//dt : 크기 업데이트 주기(이 함수 호출 주기)

	//Cooldown(s)동안 0 -> 2Pi가 되어야 함

	//(2Pi / Cooldown(s)) -> 1초에 이만큼 올라가야, Cooldown이 주기가 됨.

	mElapsedTime += dt;

	//overflow 방지
	if (mElapsedTime >= mCooldown)
		mElapsedTime -= mCooldown;

	float Radian = mElapsedTime * mAngularFrequency; //현재 단위 Radian

	//UE_LOG(LogTemp, Warning, TEXT("[0719] Cooldown : %.2f"), mCooldown);
	//UE_LOG(LogTemp, Warning, TEXT("[0719] ElapsedTime : %.2f"), mElapsedTime);
	//UE_LOG(LogTemp, Warning, TEXT("[0719] Radian : %.2f"), (Radian / (2 * PI))); //Cooldown동안 0~1이 되어야 함.

	float ScaleValue = FMath::Sin(Radian) * 0.5 + 1.5; //Range 1 ~ 2
	FVector NewScale = { ScaleValue, ScaleValue, ScaleValue };

	UNiagaraComponent* NiaComp = mOwnerEnemy->GetNiagaraComponent();
	NiaComp->SetVariableVec3(FName("User.ScaleVector"), NewScale);
	UStaticMeshComponent* MeshComp = Cast<UStaticMeshComponent>(mOwnerEnemy->GetComponentByClass(UStaticMeshComponent::StaticClass()));
	if (MeshComp)
		MeshComp->SetRelativeScale3D(NewScale * 2);

}

void UEnemySizePulseAbility::Release()
{
	Super::Release();
}
