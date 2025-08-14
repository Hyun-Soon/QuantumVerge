// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyInstantSlowAuraAbility.h"
#include "GameplayEffectDebuffSlowInstant.h"
#include "GameplayEffectRecoverSlowInstant.h"
#include "GameplayEffectLibrary.h"
#include "EnemyBase.h"
#include "CustomGameInstance.h"
#include "Core/FX/FXManagerSubsystem.h"


UEnemyInstantSlowAuraAbility::UEnemyInstantSlowAuraAbility()
{
	//static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraSys(TEXT("/Script/Niagara.NiagaraSystem'/Game/Materials/EnemyMaterials/NS_DistortionDonut.NS_DistortionDonut'"));
	//if (NiagaraSys.Succeeded())
	//	mNiagaraSys = NiagaraSys.Object;

	static ConstructorHelpers::FObjectFinder<UMaterialInstance>	AuraMaterial(TEXT("/Script/Engine.MaterialInstanceConstant'/Game/Materials/M_EntropicSingularities_Inst.M_EntropicSingularities_Inst'"));
	if (AuraMaterial.Succeeded())
		mAuraMaterial = AuraMaterial.Object;

	static ConstructorHelpers::FObjectFinder<UStaticMesh>	SphereMeshAsset(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (SphereMeshAsset.Succeeded())
		mSphereMesh = SphereMeshAsset.Object;
}

void UEnemyInstantSlowAuraAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	mOwnerEnemy.Get()->mAbilities.Add(this);

	USphereComponent* Sphere = NewObject<USphereComponent>(mOwnerEnemy.Get());
	Sphere->RegisterComponent();
	Sphere->SetCollisionProfileName(TEXT("EnemySkill"));
	Sphere->AttachToComponent(mOwnerEnemy->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	Sphere->SetSphereRadius(mAttackRange);
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &UEnemyInstantSlowAuraAbility::DebuffSlowInstant);
	Sphere->OnComponentEndOverlap.AddDynamic(this, &UEnemyInstantSlowAuraAbility::RecoverSlowInstant);

	UStaticMeshComponent* SphereMeshComp = NewObject<UStaticMeshComponent>(mOwnerEnemy.Get());
	SphereMeshComp->RegisterComponent();
	SphereMeshComp->SetStaticMesh(mSphereMesh);
	SphereMeshComp->SetCollisionProfileName(TEXT("IgnoreComponent"));
	SphereMeshComp->AttachToComponent(mOwnerEnemy->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	//Mesh 크기 조정
	FVector OrigMeshSize = SphereMeshComp->GetStaticMesh()->GetBounds().BoxExtent;
	FVector Scale = FVector(mAttackRange) / OrigMeshSize;
	SphereMeshComp->SetWorldScale3D(Scale);
	SphereMeshComp->SetMaterial(0, mAuraMaterial);
}

void UEnemyInstantSlowAuraAbility::DebuffSlowInstant(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{

	UGameplayEffectLibrary::ApplyDebuffEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), UGameplayEffectDebuffSlowInstant::StaticClass(), 0.0f, mSkillCoef);
}

void UEnemyInstantSlowAuraAbility::RecoverSlowInstant(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	UGameplayEffectLibrary::ApplyRecoverEffect(mOwnerEnemy.Get(), mOwnerEnemy->GetTarget(), UGameplayEffectRecoverSlowInstant::StaticClass(), 0.0f, mSkillCoef);
}

void UEnemyInstantSlowAuraAbility::Release()
{
	Super::Release();
}
