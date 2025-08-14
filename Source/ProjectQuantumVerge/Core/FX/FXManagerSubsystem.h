// Filename: FXManagerSubsystem.h
// Description: VFX,SFX 담당 매니저 클래스
// Author: 임현순
// Date: 2025-07-24
// Related: AudioDevice.h, SoundClass.h, SoundMix.h

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "UObject/SoftObjectPtr.h"
#include "FXOptionSaveGame.h"
#include "FXManagerSubsystem.generated.h"

class FAudioDevice;
class USoundClass;
class USoundMix;

UCLASS()
class PROJECTQUANTUMVERGE_API UFXManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFXManagerSubsystem();
	~UFXManagerSubsystem();

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	void SaveOptionData();
	UFXOptionSaveGame* LoadOptionData();

UPROPERTY()
TObjectPtr<UAudioComponent> mCurrentBGMAudioComp = nullptr; 

//----------------SFX----------------
private:
	USoundMix* mSoundMix = nullptr;
	USoundClass* mBGMClass = nullptr;
	USoundClass* mSFXClass = nullptr;
	
	TObjectPtr<USoundAttenuation> mAttenuation;

private:
	float mBGMMultiplier = 1.0f;
	float mSFXMultiplier = 1.0f;

	TMap<FString, USoundBase*> mCachedSoundMap;

public:
	void PlaySFXAtLocation(const UObject* WorldContextObject, const TSoftObjectPtr<USoundBase>& SoftPtr, FVector Location);
	UAudioComponent* PlayBGM(const UObject* WorldContextObject, const TSoftObjectPtr<USoundBase>& SoftPtr, bool bLoop, float FadeDuration = 2.0f);
	void Play2DSound(const UObject* WorldContextObject, const TSoftObjectPtr<USoundBase>& SoftPtr);
	USoundBase* GetSoundAsset(const TSoftObjectPtr<USoundBase>& SoftPtr, USoundClass* SoundClass);
	void StopBGMWithFade(float FadeDuration);


	void SetBGMVolume(float Volume);
	void SetSFXVolume(float Volume);
	float GetBGMVolume() const
	{
		return mBGMMultiplier;
	}
	float GetSFXVolume() const
	{
		return mSFXMultiplier;
	}

	USoundClass* GetBGMClass() const
	{
		return mBGMClass;
	}

	USoundClass* GetSFXClass() const
	{
		return mSFXClass;
	}

//----------------VFX----------------
private:
	bool bIsEnabledVFX = true;
	bool bIsEnabledDamageDisplay = true;

	TMap<FString, UNiagaraSystem*> mCachedVFXMap;

	const FString DefualtKey = TEXT("Default");

	UPROPERTY()
	TSoftObjectPtr<UNiagaraSystem> mDefaultHit;

	UPROPERTY()
	TSoftObjectPtr<UNiagaraSystem> mDefaultDeath;


public:
	// NiagaraSystem 캐싱해서 반환
	UNiagaraSystem* GetVFX(FString VFXName, const TSoftObjectPtr<UNiagaraSystem>& SoftPtr);

	UNiagaraComponent* SpawnNiagaraAtLocation(
		UObject* Spawner,
		FString EffectName,
		const TSoftObjectPtr<UNiagaraSystem>& SoftPtr,
		FVector Location,
		FVector Scale = FVector::OneVector,
		float Size = 1.0f,
		FRotator Rotation = FRotator::ZeroRotator,
		FLinearColor Color = FLinearColor::White
	);

	UNiagaraComponent* AttachNiagaraTo(
		AActor* Spawner,
		FString EffectName,
		const TSoftObjectPtr<UNiagaraSystem>& SoftPtr,
		FVector Offset = FVector::ZeroVector, 
		FVector Scale = FVector::OneVector,
		float Size = 1.0f,
		FRotator Rotator = FRotator::ZeroRotator,
		FLinearColor Color = FLinearColor::White
	);

	FString CreateKey(UObject* Spawner, FString EffectName);

	void SetVFXEnabled(bool Enabled)
	{
		bIsEnabledVFX = Enabled;
	}

	void SetDamageDisplayEnabled(bool Enabled)
	{
		bIsEnabledDamageDisplay = Enabled;
	}

	bool IsVFXEnabled()
	{
		return bIsEnabledVFX;
	}
	bool IsDamageDisplayEnabled() const
	{
		return bIsEnabledDamageDisplay;
	}
};