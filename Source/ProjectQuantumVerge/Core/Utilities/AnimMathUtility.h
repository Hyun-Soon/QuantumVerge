// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "EngineMinimal.h"

/**
 * 
 */
class PROJECTQUANTUMVERGE_API FAnimMathUtility
{
//private:
//	AnimMathUtility();
//	~AnimMathUtility();

public:
	//갑자기 확 커지며 튀어나왔다가 바로 원래 배율로 줄어드는 이펙트를  구현할 방정식
	// --->  Scale 에 반영
	static float EaseInBack(float t, float C1 = 1.70158f)
	{
		return C1 * t * t * ((C1 + 1) * t - C1);
	}

	//통통 튕기는 효과의 float 값을 반환함
	// --->  Scale 에 반영
	static float EaseOutBack(float t, float C1 = 1.70158f)
	{
		float oneMinusT = t - 1.0f;
		return 1.0f + C1 * oneMinusT * oneMinusT * ((C1 + 1.0f) * oneMinusT + C1);
	}

	// Ease InOut Back (처음과 끝에서 튐)
	static float EaseInOutBack(float t, float C1 = 1.70158f)
	{
		const float C2 = C1 * 1.525f;

		if (t < 0.5f)
		{
			float f = 2.0f * t;
			return 0.5f * (f * f * ((C2 + 1) * f - C2));
		}
		else
		{
			float f = 2.0f * t - 2.0f;
			return 0.5f * (f * f * ((C2 + 1) * f + C2) + 2.0f);
		}
	}


	// --- ELASTIC ---

	static float EaseInElastic(float t, float Amplitude = 1.0f, float Period = 0.3f)
	{
		if (t == 0.0f || t == 1.0f) return t;
		float s = Period / (2.0f * PI) * FMath::Asin(1.0f / Amplitude);
		t -= 1.0f;
		return -(Amplitude * FMath::Pow(2.0f, 10.0f * t) * FMath::Sin((t - s) * (2.0f * PI) / Period));
	}

	static float EaseOutElastic(float t, float Amplitude = 1.0f, float Period = 0.3f)
	{
		if (t == 0.0f || t == 1.0f) return t;
		float s = Period / (2.0f * PI) * FMath::Asin(1.0f / Amplitude);
		return Amplitude * FMath::Pow(2.0f, -10.0f * t) * FMath::Sin((t - s) * (2.0f * PI) / Period) + 1.0f;
	}

	static float EaseInOutElastic(float t, float Amplitude = 1.0f, float Period = 0.45f)
	{
		if (t == 0.0f || t == 1.0f) return t;
		float s = Period / (2.0f * PI) * FMath::Asin(1.0f / Amplitude);
		t = t * 2.0f;
		if (t < 1.0f)
		{
			t -= 1.0f;
			return -0.5f * (Amplitude * FMath::Pow(2.0f, 10.0f * t) * FMath::Sin((t - s) * (2.0f * PI) / Period));
		}
		t -= 1.0f;
		return Amplitude * FMath::Pow(2.0f, -10.0f * t) * FMath::Sin((t - s) * (2.0f * PI) / Period) * 0.5f + 1.0f;
	}

	// --- BOUNCE ---

	static float EaseOutBounce(float t)
	{
		const float n1 = 7.5625f;
		const float d1 = 2.75f;

		if (t < 1.0f / d1)
			return n1 * t * t;
		else if (t < 2.0f / d1)
		{
			t -= 1.5f / d1;
			return n1 * t * t + 0.75f;
		}
		else if (t < 2.5f / d1)
		{
			t -= 2.25f / d1;
			return n1 * t * t + 0.9375f;
		}
		else
		{
			t -= 2.625f / d1;
			return n1 * t * t + 0.984375f;
		}
	}

	static float EaseInBounce(float t)
	{
		return 1.0f - EaseOutBounce(1.0f - t);
	}

	static float EaseInOutBounce(float t)
	{
		return (t < 0.5f)
			? (0.5f * EaseInBounce(t * 2.0f))
			: (0.5f * EaseOutBounce(t * 2.0f - 1.0f) + 0.5f);
	}

	// --- EXPONENTIAL ---

	static float EaseInExpo(float t)
	{
		return (t == 0.0f) ? 0.0f : FMath::Pow(2.0f, 10.0f * (t - 1.0f));
	}

	static float EaseOutExpo(float t)
	{
		return (t == 1.0f) ? 1.0f : 1.0f - FMath::Pow(2.0f, -10.0f * t);
	}

	static float EaseInOutExpo(float t)
	{
		if (t == 0.0f) return 0.0f;
		if (t == 1.0f) return 1.0f;

		if (t < 0.5f)
			return 0.5f * FMath::Pow(2.0f, 20.0f * t - 10.0f);
		else
			return 1.0f - 0.5f * FMath::Pow(2.0f, -20.0f * t + 10.0f);
	}

	// Power 계열 EaseOut
	static float EaseOut(float Alpha, float Exponent)
	{
		// Alpha = 0 ~ 1
		return 1.f - FMath::Pow(1.f - Alpha, Exponent);
	}

	// 순간적으로 커졌다가 다시 작아지는 값을 반환함 
	// 프로그레션을 Alpha 로
	// 전체 강도를 Overshoot 에 넣으면 그래프가 결정됨
	static float OvershootFlash(float Alpha, float Overshoot)
	{
		float Clamped = FMath::Clamp(Alpha, 0.0f, 1.0f);
		float Interpolated = FMath::Lerp(Overshoot, 1.0f, EaseOut(Clamped, 2.0f));
		return Interpolated;

	}

	// 순간적으로 튀어오르고 (원래 크기 초과하여)
	// 다시 원래 크기로 돌아오는 그래프
	static float OvershootWithPeak(float Alpha)
	{
		float Clamped = FMath::Clamp(Alpha, 0.0f, 1.0f);

		constexpr float A = 0.2f;  // 오버슈팅 양
		constexpr float B = 6.28f; // 주기 (2π로 한 번 튀기)
		constexpr float C = 4.0f;  // 감쇠 강도

		float Value = 1.0f + A * FMath::Sin(B * Clamped) * FMath::Exp(-C * Clamped);

		// 마지막 알파 값 근처에선 1로 강제 고정
		if (Clamped >= 0.999f)
			return 1.0f;

		return Value;
	}


	static float CalcAnimStrengthFromPercentDamage(float PercentDamage)
	{
		if (PercentDamage >= 0.7f)
		{
			return 4.5f;
		}
		else if (PercentDamage >= 0.33f)
		{
			return 2.3f;
		}
		if (PercentDamage)
		{
			return 1.0f;
		}
		else
			return 1.0f;
	}

	// 지정된 시간 동안 흔들림 비틀림 회전을 반환하는 함수
	static FRotator GetDistortionRotation(float Time, float Frequency = 10.0f, float Intensity = 5.0f)
	{
		float Sway = FMath::Sin(Time * Frequency) * Intensity;     // 좌우 흔들림
		float Twist = FMath::Cos(Time * Frequency * 0.5f) * Intensity * 0.3f; // 앞뒤 흔들림
		float NoiseZ = FMath::PerlinNoise1D(Time * Frequency) * Intensity * 0.5f; // 랜덤한 Z축 회전

		return FRotator(Sway, Twist, NoiseZ);
	}

};
