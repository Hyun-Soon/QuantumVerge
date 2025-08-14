// Fill out your copyright notice in the Description page of Project Settings.
// Filename: CExpCalculator.h
// Description: 경험치 방정식을 정의하고 계산하여 반환해주기 위한 Static 함수 클래스
// Author: 현승학
// Date: 2025-07-16
// Related: None

#pragma once

//#include "EngineMinimal.h"

// [Class] CExpCalculator
// Description: 경험치를 계산하기 위한 계산기입니다 
// Usage: 다음 레벨 필요 경험치 반환, 현재 경험치 획득 진행률 반환 등 계산기 본연의 임무를 담당합니다
class PROJECTQUANTUMVERGE_API CExpCalculator
{
private:
	CExpCalculator();
	~CExpCalculator();
	
	// 이 멤버들은 방정식 결과값의 그래프 형태를 결정하는 주요 요소들입니다
	// 정적 변수이므로 수정하려면 CPP 로 가서 초기화 한 것 수정해야 함.
	static float mExponent; //= 1.7f;
	static float mMultiplier; //= 1.5f;
	static float mConstant; //= 1000.0f;

public:
	// 경험치 기본 방정식입니다  위에 정의한 정적 float 멤버들이 이 방정식의 그래프를 결정합니다
	static float GetValueByFormula(float InputLevel)
	{
		float Result;

		Result = mMultiplier * FMath::Pow(InputLevel, mExponent) + mConstant;
		Result = FMath::TruncToFloat(Result);

		return Result;
	}

	// 다음레벨 필요 경험치를 반환합니다
	static float GetExpNextLevel(float CurrentLevel)
	{
		// 호출 하는 단위에서 0 반환하면 예외 처리 하면 됨
		if (CurrentLevel <= 0)
			return 0;

		float ExpToNextLvl = GetValueByFormula(CurrentLevel);

		return ExpToNextLvl;
	}

	// 현재 레벨의 경험치 시작 점을 반환합니다 (누적아닙니다. 누적개념 필요 없어서 구현안합니다)
	static float GetExpCurrentLevelStart(float CurrentLevel)
	{
		// 호출 하는 단위에서 0 반환하면 예외 처리 하면 됨
		if (CurrentLevel <= 0)
			return 0;

		float ExpStartPoint = GetValueByFormula(CurrentLevel - 1);

		return ExpStartPoint;
	}

	// 현재 레벨과 현재 경험치를 전달하면 진행률 0 -1f 로  반환해줍니다
	static float GetCurrentProgress(float CurrentLevel, float CurrentExp)
	{
		if (CurrentLevel <= 0 || CurrentExp <= 0)
			return 0;

		float ExpReqNext = GetExpNextLevel(CurrentLevel);
		
		// 현재 경험치가 다음레벨 요구량보다 많으면 
		// 코드에 뭔가 문제가 생긴것입니다.  0 반환합니다
		if (ExpReqNext < CurrentExp)
			return 0;

		float ProgressPercent;
		ProgressPercent = CurrentExp / ExpReqNext;
		ProgressPercent = FMath::Clamp(ProgressPercent, 0.0f, 1.0f);

		return ProgressPercent;
	}
};

