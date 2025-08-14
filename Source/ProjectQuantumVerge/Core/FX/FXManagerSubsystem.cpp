// Fill out your copyright notice in the Description page of Project Settings.


#include "FXManagerSubsystem.h"
#include "AudioDevice.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"


UFXManagerSubsystem::UFXManagerSubsystem()
{
	UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem] Constructor Called"));
	static ConstructorHelpers::FObjectFinder<USoundMix> FXSoundMix(TEXT("/Script/Engine.SoundMix'/Game/Blueprint/Audio/MasterSoundClassMix.MasterSoundClassMix'"));
	if (FXSoundMix.Succeeded())
	{
		mSoundMix = FXSoundMix.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundClass> BGMSoundClass(TEXT("/Script/Engine.SoundClass'/Game/Blueprint/Audio/Music/MasterMusicClass.MasterMusicClass'"));
	if (BGMSoundClass.Succeeded())
	{
		mBGMClass = BGMSoundClass.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundClass> SFXSoundClass(TEXT("/Script/Engine.SoundClass'/Game/Blueprint/Audio/SFX/MasterSFXSoundClass.MasterSFXSoundClass'"));
	if (SFXSoundClass.Succeeded())
	{
		mSFXClass = SFXSoundClass.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundAttenuation> Attenuation(TEXT("/Script/Engine.SoundAttenuation'/Game/Blueprint/Audio/CustomAttenuation.CustomAttenuation'"));
	if (Attenuation.Succeeded())
	{
		mAttenuation = Attenuation.Object;
	}
}

UFXManagerSubsystem::~UFXManagerSubsystem()
{
	//SaveOptionData();
	//UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem] Destructor Called"));
}

void UFXManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	if (!mSoundMix || !mBGMClass || !mSFXClass)
		return;
	
	//Override 방식
	UGameplayStatics::SetSoundMixClassOverride(GetWorld(), mSoundMix, mBGMClass, mBGMMultiplier, 1.0f, 0.0f, true);
	UGameplayStatics::SetSoundMixClassOverride(GetWorld(), mSoundMix, mSFXClass, mSFXMultiplier, 1.0f, 0.0f, true);

	//Additive 방식
	//UGameplayStatics::PushSoundMixModifier(mCachedWorld.Get(), mSoundMix);
}

void UFXManagerSubsystem::SaveOptionData()
{
	UFXOptionSaveGame* SaveGameInst = Cast<UFXOptionSaveGame>(UGameplayStatics::CreateSaveGameObject(UFXOptionSaveGame::StaticClass()));
	if (!SaveGameInst)
		return;

	UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::SaveOptionData()] SaveOptionData() Called"));
	SaveGameInst->mBGMMultiplier = mBGMMultiplier;
	SaveGameInst->mSFXMultiplier = mSFXMultiplier;
	SaveGameInst->bIsEnabledVFX = bIsEnabledVFX;
	SaveGameInst->bIsEnabledDamageDisplay = bIsEnabledDamageDisplay;

	bool bSaveResult = UGameplayStatics::SaveGameToSlot(SaveGameInst, TEXT("FXOptionSaveSlot"), 0);
	if (!bSaveResult)
		UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::SaveOptionData()] Save Failed"));
}

UFXOptionSaveGame* UFXManagerSubsystem::LoadOptionData()
{
	if (UGameplayStatics::DoesSaveGameExist(TEXT("FXOptionSaveSlot"), 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::LoadOptionData()] OptionSave Loaded"));
		return Cast<UFXOptionSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("FXOptionSaveSlot"), 0));
	}
	UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::LoadOptionData()] OptionSave Not Exist"));
	return nullptr;
}

void UFXManagerSubsystem::PlaySFXAtLocation(
	const UObject* WorldContextObject, 
	const TSoftObjectPtr<USoundBase>& SoftPtr, 
	FVector Location)
{
	//USoundBase* SFXAsset = GetSoundAsset(SFXName, SoftPtr, mSFXClass);
	USoundBase* SFXAsset = GetSoundAsset(SoftPtr, mSFXClass);
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), SFXAsset, Location);
}

UAudioComponent* UFXManagerSubsystem::PlayBGM(
	const UObject* WorldContextObject,
	const TSoftObjectPtr<USoundBase>& SoftPtr,
	bool bLoop,
	float FadeDuration
	)
{

	// 기존에 재생중인 BGM 이 있다면 FadeOut 시킨다 -> 기본값 2.0초
	if (mCurrentBGMAudioComp && mCurrentBGMAudioComp->IsPlaying())
	{
		mCurrentBGMAudioComp->FadeOut(FadeDuration, 0.0f);
	}
	
	//USoundBase* BGMAsset = GetSoundAsset(BGMName, SoftPtr, mBGMClass);
	USoundBase* BGMAsset = GetSoundAsset(SoftPtr, mBGMClass);
	if (bLoop)
		BGMAsset->Duration = INDEFINITELY_LOOPING_DURATION;
	//UGameplayStatics::PlaySound2D(WorldContextObject, BGMAsset);
	//UAudioComponent* BGMAudioComp
	
	// 오디오 컴포넌트 하나에 바인딩시키고 페이드 인 적용하여 안겹치게 재생시키기
	mCurrentBGMAudioComp = UGameplayStatics::SpawnSound2D(GetWorld(), 
		BGMAsset,			// Asset
		1.0f,					// Start Volume
		1.0f,					// Pitch
		0.0f,					//	StartTime
		nullptr,				// Attenuation Set
		false);				// 

	FTimerHandle BGMTransitionTimer;
	
	if (mCurrentBGMAudioComp) {

		mCurrentBGMAudioComp->FadeIn(FadeDuration, 1.0f);
	}

	/*GetWorld()->GetTimerManager().SetTimer(BGMTransitionTimer, [this, FadeDuration]() {
		if (mCurrentBGMAudioComp) {

			mCurrentBGMAudioComp->FadeIn(FadeDuration, 1.0f);
		}
		}, FadeDuration, false);*/

	return mCurrentBGMAudioComp;

}

void UFXManagerSubsystem::Play2DSound(const UObject* WorldContextObject, const TSoftObjectPtr<USoundBase>& SoftPtr)
{
	//USoundBase* SoundAsset = GetSoundAsset(SoundName, SoftPtr, mSFXClass);
	USoundBase* SoundAsset = GetSoundAsset(SoftPtr, mSFXClass);
	UGameplayStatics::PlaySound2D(WorldContextObject, SoundAsset);
}

USoundBase* UFXManagerSubsystem::GetSoundAsset(const TSoftObjectPtr<USoundBase>& SoftPtr, USoundClass* SoundClass)
{
	if (mCachedSoundMap.Contains(SoftPtr.GetAssetName()))
	{
		return mCachedSoundMap[SoftPtr.GetAssetName()];
	}

	if (SoftPtr.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[FXManager::GetSFX] SoftPtr is null for %s"), *SoftPtr.GetAssetName());
		return nullptr;
	}

	USoundBase* LoadedSound = SoftPtr.LoadSynchronous();
	if (LoadedSound)
	{
		LoadedSound->SoundClassObject = SoundClass;
		LoadedSound->AttenuationSettings = mAttenuation;
		mCachedSoundMap.Add(SoftPtr.GetAssetName(), LoadedSound);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[FXManager::GetSFX] Failed to load SoundBase : %s"), *SoftPtr.ToString());
	}

	return LoadedSound;
}

void UFXManagerSubsystem::StopBGMWithFade(float FadeDuration)
{
	if (mCurrentBGMAudioComp && mCurrentBGMAudioComp->IsPlaying())
	{
		mCurrentBGMAudioComp->FadeOut(FadeDuration, 0.0f);
		mCurrentBGMAudioComp = nullptr;
	}
}

void UFXManagerSubsystem::SetBGMVolume(float Volume)
{
	//Options UI 일관성을 위해 멤버변수 저장
	mBGMMultiplier = Volume;

	UGameplayStatics::SetSoundMixClassOverride(GetWorld(), mSoundMix, mBGMClass, mBGMMultiplier, 1.0f, 0.0f, true);
}

void UFXManagerSubsystem::SetSFXVolume(float Volume)
{
	//Options UI 일관성을 위해 멤버변수 저장
	mSFXMultiplier = Volume;

	UGameplayStatics::SetSoundMixClassOverride(GetWorld(), mSoundMix, mSFXClass, mSFXMultiplier, 1.0f, 0.0f, true);
}

UNiagaraSystem* UFXManagerSubsystem::GetVFX(FString VFXName, const TSoftObjectPtr<UNiagaraSystem>& SoftPtr)
{
	if (mCachedVFXMap.Contains(VFXName))
	{
		return mCachedVFXMap[VFXName];
	}

	if (SoftPtr.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[FXManager::GetVFX] SoftPtr is null for %s"), *VFXName);
		return nullptr;
	}

	UNiagaraSystem* LoadedSystem = SoftPtr.LoadSynchronous();
	if (LoadedSystem)
	{
		mCachedVFXMap.Add(VFXName, LoadedSystem);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[FXManager::GetVFX] Failed to load NiagaraSystem: %s"), *SoftPtr.ToString());
	}

	return LoadedSystem;
}

UNiagaraComponent* UFXManagerSubsystem::SpawnNiagaraAtLocation(
	UObject* Spawner,
	FString EffectName,
	const TSoftObjectPtr<UNiagaraSystem>& SoftPtr,
	FVector Location,
	FVector Scale,
	float Size,
	FRotator Rotation,
	FLinearColor Color
	)
{
	if (!bIsEnabledVFX)
	{
		UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::SpawnNiagaraAtLocation] bIsEnabledVFX : %s"), bIsEnabledVFX ? TEXT("true") : TEXT("false"));
		if (SoftPtr.IsNull())
		{
			UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::SpawnNiagaraAtLocation] SoftPtr is nullptr!!!"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("[UFXManagerSubsystem::SpawnNiagaraAtLocation] bIsEnabledVFX is False"));
		}
		return nullptr;
	}

	FString Key = CreateKey(Spawner, EffectName);

	UNiagaraSystem* NiaSys = GetVFX(Key, SoftPtr);
	if (!NiaSys)
	{
		UE_LOG(LogTemp, Warning, TEXT("[FXManagerSubsystem::SpawnNiagaraAtLocation] GetVFX returned nullptr"));
		return nullptr;
	}

	UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		Spawner,
		NiaSys,
		Location,
		Rotation,
		Scale,
		true,
		true,
		ENCPoolMethod::None,
		true
	);

	if (!NiagaraComp)
		return nullptr;

	NiagaraComp->SetVariableLinearColor(FName("Color"), Color);
	NiagaraComp->SetVariableVec3(FName("Scale"), Scale);
	NiagaraComp->SetVariableFloat(FName("Size"), Size);

	return NiagaraComp;
}

UNiagaraComponent* UFXManagerSubsystem::AttachNiagaraTo(
	AActor* Spawner,
	FString EffectName,
	const TSoftObjectPtr<UNiagaraSystem>& SoftPtr,
	FVector Offset,
	FVector Scale,
	float Size,
	FRotator Rotator,
	FLinearColor Color
	)
{
	if (!Spawner)// || SoftPtr.IsNull())
		return nullptr;

	FString Key = CreateKey(Spawner, EffectName);

	UNiagaraSystem* NiaSys = GetVFX(Key, SoftPtr);
	if (!NiaSys)
	{
		UE_LOG(LogTemp, Warning, TEXT("[FXManagerSubsystem::AttachNiagaraTo] GetVFX returned nullptr"));
		return nullptr;
	}

	UNiagaraComponent* NiagaraComp = NewObject<UNiagaraComponent>(Spawner, TEXT(""));
	NiagaraComp->RegisterComponent();
	NiagaraComp->SetAsset(NiaSys);
	NiagaraComp->AttachToComponent(Spawner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	NiagaraComp->SetRelativeLocation(Offset);
	NiagaraComp->SetRelativeRotation(Rotator);
	NiagaraComp->SetVariableLinearColor(FName("Color"), Color);
	NiagaraComp->SetVariableVec3(FName("Scale"), Scale);
	NiagaraComp->SetVariableFloat(FName("Size"), Size);

	return NiagaraComp;
}

FString UFXManagerSubsystem::CreateKey(UObject* Spawner, FString EffectName)
{
	if (!Spawner)
		return TEXT("");

	FString Key = FString(Spawner->GetClass()->GetName()) + EffectName;

	return Key;
}
