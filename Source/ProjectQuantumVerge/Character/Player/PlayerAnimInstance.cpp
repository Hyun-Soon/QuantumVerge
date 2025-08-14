// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerAnimInstance.h"
#include "PlayerCharacter.h"

UPlayerAnimInstance::UPlayerAnimInstance()
{
}

void UPlayerAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	if (APlayerCharacter* PL = Cast<APlayerCharacter>(GetOwningActor()))
	{
		PL->SetPlayerAnimInstance(this);
	}
}

