// Fill out your copyright notice in the Description page of Project Settings.


#include "Wavelets.h"

AWavelets::AWavelets()
	: mColonyNum(5) //temp
{
//Debug
#if WITH_EDITOR
	mDebugColor = FColor::Blue;
#endif

}

void AWavelets::BeginPlay()
{

	Super::BeginPlay();

	//Cause EXCEPTION_STACK_OVERFLOW(recursive)
	/*float dTheta = 360.0f / mColonyNum;

	FVector SpawnBasePosition = GetActorLocation();
	FVector SpawnOffset = GetActorForwardVector() * mCapsule->GetScaledCapsuleRadius() * 2.5f;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	
	

	for (int SpawnCnt = 0; SpawnCnt < mColonyNum; ++SpawnCnt)
	{
		AEnemyBase* SpawnedEnemy = GetWorld()->SpawnActor<AEnemyBase>(
			AWavelets::StaticClass(),
			SpawnBasePosition + SpawnOffset,
			FRotator::ZeroRotator,
			SpawnParams
		);

		SpawnOffset.RotateAngleAxis(dTheta, FVector::ZAxisVector);
	}*/

	//FLinearColor test;
}

const uint8 AWavelets::GetColonyNum() const
{
	return mColonyNum;
}

void AWavelets::SetColonyNum(uint8 ColonyNum)
{
	mColonyNum = ColonyNum;
}




