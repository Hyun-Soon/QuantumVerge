// Fill out your copyright notice in the Description page of Project Settings.
// Filename: GameplayAbility_AutoSkill.cpp
// Description: 플레이어 스킬을 자동으로 트리거하는 어빌리티이다
// Author: 현승학
// Date: 2025-07-11
// Related: PlayerAbilityBase.h   UPlayerSkillData



#include "PlayerAutoSkill.h"
#include "PlayerCharacter.h"
#include "Components/SkillManagerComponent.h"

#include "ProjectileTest.h"
#include "Pooling/PlayerProjectilePoolManager.h"
#include "GameFramework/ProjectileMovementComponent.h"

#include "GameplayController.h"
#include "GameMode/CombatGameMode.h"

#include "GameplaySystem/CombatStatsSubsystem.h"

UPlayerAutoSkill::UPlayerAutoSkill()
{
    //InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerExecution;
}


bool UPlayerAutoSkill::CanActivateAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayTagContainer* SourceTags,
    const FGameplayTagContainer* TargetTags,
    FGameplayTagContainer* OptionalRelevantTags
) const
{

    // 0. 부모 함수의 CanActivateAbility 에서 false 면 바로 빠져나온다
    bool SuperResult = Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
    if (!SuperResult)
        return false;

    // 1. 이게 호출될때 받은 스킬을 역으로 추적하여 SkillData 를 받아온다
    APlayerCharacter* Player = Cast<APlayerCharacter>(ActorInfo->AvatarActor);
    if (!Player)
        return false;

    USkillManagerComponent* SkillManager = Player->GetSkillManagerComponent();
    if (!SkillManager)
        return false;

    /*UPlayerSkillData* SkillData = SkillManager->FindSkillByClass(GetClass());
    if (!SkillData)
    {
        UE_LOG(LogTemp, Warning, TEXT("SkillData not found for class %s"), *GetClass()->GetName());
        return false;
    }*/

    UPlayerSkillData* SkillData = SkillManager->PeekPendingActivation(GetClass());
    
    if (!SkillData)
    {
        UE_LOG(LogTemp, Warning, TEXT("UPlayerAutoSkill :: CanActivateAbility :: SkillData not found for class %s"), *SkillData->SkillID.ToString());
        return false;
    }


    // 2. 스킬 정보에서 요구하는 태그정보를 가지고 소유자의 ASC 내에서 보유한 태그를 반환하여 스킬 사용 자격여부 (태그조건) 에 통과하는지 검사를 한다. 
    UAbilitySystemComponent* ASC = Player->GetAbilitySystemComponent();
    if (!ASC)
        return false;

    
    //행위자 스킬 사용 자격 검증  (태그를 통하여)

    //스킬 사용에 필수인 태그 들이 있는 경우 보유했는지 검출함
    int32 RequiredTagCount = SkillData->RequiredTags.Num();

    if (RequiredTagCount > 0)
    {
        for (int32 i = 0; i < RequiredTagCount; ++i)
        {
            //필수 태그 안가지고 있으면 엑티베이션 거부 -> 캐시도 휘발시킴
            if (!ASC->HasMatchingGameplayTag(SkillData->RequiredTags[i]))
            {
                return false;
            }
        }
    }

    //스킬 사용을 못하게 막는 태그가 있을 시 검출함
    int32 BlockedTagCount = SkillData->BlockedTags.Num();

    if (BlockedTagCount > 0)
    {
        for (int32 i = 0; i < BlockedTagCount; ++i)
        {
            //이 어빌리티를 블록하는 태그 있으면 중단  -> 캐시도 꼭 휘발 시킴
            if (ASC->HasMatchingGameplayTag(SkillData->BlockedTags[i]))
            {
                return false;
            }
        }
    }


    // 검사를 통과하면 true 반환  ---> 내부적으로 true 를 받아 처리되면  ActivateAbility 로 넘어가게 된다
    //UE_LOG(LogTemp, Warning, TEXT("CanActivateAbility :: Passed !!  Now ready to ActivateAbility ----->"));
    return true;
}



void UPlayerAutoSkill::ActivateAbility(const FGameplayAbilitySpecHandle Handle, 
    const FGameplayAbilityActorInfo* ActorInfo, 
    const FGameplayAbilityActivationInfo ActivationInfo, 
    const FGameplayEventData* TriggerEventData)
{
    //UE_LOG(LogTemp, Warning, TEXT("ActivateAbility :: Start ActivateAbility!"));
    
    //이게 호출되는 시점에 캐싱해둔 스킬을 가져오고 캐시는 휘발 시킨다
    APlayerCharacter* Player = Cast<APlayerCharacter>(ActorInfo->AvatarActor);
    if (!Player) 
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }

    USkillManagerComponent* SkillManager = Player->GetSkillManagerComponent(); 
    if (!SkillManager) 
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }

    //UPlayerSkillData* SkillData = SkillManager->FindSkillByClass(GetClass());
    //if (!SkillData)
    //{
    //    UE_LOG(LogTemp, Warning, TEXT("SkillData not found for class %s"), *GetClass()->GetName());
    //    return;
    //}

    mRuntimeSkillData = SkillManager->ConsumePendingSkillData(GetClass());

    mSecondaryPosotionInfos = SkillManager->ConsumePendingSecondaryInfo();

    if (!mRuntimeSkillData)
    {
        UE_LOG(LogTemp, Warning, TEXT("SkillData from cached not found for class %s"), *GetClass()->GetName());
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }

    AActor* OwnerActor = GetOwningActorFromActorInfo();
    if (!OwnerActor)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }
    
    //어빌리티 시작 ----> 분기 처리로 각타입에 맞는 별도의 스킬 어빌리티 발동
    bool IsSucceded = false;
    
    //switch (SkillData->SkillType)
    switch (mRuntimeSkillData->SkillType)
    {
    case ESkillType::ProjectileDamage:
        //UE_LOG(LogTemp, Warning, TEXT("Try ActivateProjectileAbility"));
        //IsSucceded = ActivateProjectileAbility(SkillData, OwnerActor);
        IsSucceded = ActivateProjectileAbility(mRuntimeSkillData, OwnerActor);
        //UE_LOG(LogTemp, Warning, TEXT("Current RuntimeSkillData = %s"), *mRuntimeSkillData->SkillID.ToString());
        break;
    case ESkillType::AreaDamage:
        break;
    case ESkillType::ProjectileDamageOnTime:
        break;
    case ESkillType::AreaDamageOnTime:
        break;
    }
    
    if(IsSucceded)
    {
        //UE_LOG(LogTemp, Warning, TEXT("AutoSkillAbility Activated Successfully!"));
        // 통계 누적
        UWorld* World = ActorInfo ? ActorInfo->AvatarActor->GetWorld() : nullptr;

        if (World && World->GetGameInstance())
        {
            UCombatStatsSubsystem* StatsSystem = World->GetGameInstance()->GetSubsystem<UCombatStatsSubsystem>();
            if (StatsSystem)
            {
                StatsSystem->UpdateCombatStat(mRuntimeSkillData->SkillTag, 1, 0, nullptr, 0);
            }
        }
        
    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
    // <------ 어빌리티 종료
}

bool UPlayerAutoSkill::ActivateProjectileAbility(UPlayerSkillData* SkillData, AActor* OwnerActor)
{
    //스킬이 유효하면 스킬 작동을 수행
    if (!SkillData || !SkillData->ProjectileClass)
        return false;

    ACharacter* Character = Cast<ACharacter>(OwnerActor);
    if (!Character)
        return false;

    //투사체 발사를 구현하기
    //
    //발사 위치 및 방향 설정
    // 부가투사체인 경우 
    FVector SpawnLocation;
    FRotator ForwardRot;
    if (mSecondaryPosotionInfos.Location == FVector::ZeroVector)
    {
        SpawnLocation = Character->GetActorLocation(); // 위치 설정
        ForwardRot = Character->GetMesh()->GetComponentRotation();
        ForwardRot.Yaw += 90.f;
    }
    else
    {
        SpawnLocation = mSecondaryPosotionInfos.Location;
        ForwardRot = mSecondaryPosotionInfos.Rotation;
    }
    int32 Count = SkillData->ProjectileCount;

    // *** 풀링 메서드 시작 
    // 1. CombatGameMode에서 풀 매니저 접근
    ACombatGameMode* GM = Cast<ACombatGameMode>(UGameplayStatics::GetGameMode(OwnerActor->GetWorld()));
    if (!GM || !GM->GetProjectilePoolManager())
        return false;
    //풀링 매니저 얻어오기 
    APlayerProjectilePoolManager* PoolManager = GM->GetProjectilePoolManager();
    
    // =========================
    // >>> 스킬 업그레이드 반영
    // =========================
    FSkillUpgradeValues Upgrades;

    // 업그레이드 된 추가 투사체를 가져옴
    
    if (APlayerCharacter* PC = Cast<APlayerCharacter>(Character))
    {
        PC->GetSkillManagerComponent()->GetUpgradeValues(SkillData->SkillTag, Upgrades);

        //UE_LOG(LogTemp, Warning, TEXT("UPlayerAutoSkill :: Added ProjectileCount on [%s] = +%0.0f"), *SkillData->SkillTag.ToString(), AddedCount);
    }

    Count += Upgrades.AddedProjectile;

    //투사체 개수 하나마다 풀데이터 1개씩 점령하여 발사하기
    for (int32 i = 0; i < Count; ++i)
    {
        float AngleOffset = 0.f;
        if (Count > 1)
            AngleOffset = SkillData->SpreadAngle * ((float(i) / (Count - 1)) - 0.5f);

        FRotator SpreadRot = ForwardRot;
        SpreadRot.Yaw += AngleOffset;
        FVector Dir = SpreadRot.Vector();
        FVector Offset = SpawnLocation + Dir * 30.f;

        // 풀 매니저에서 비활성 투사체 얻기
        AProjectileTest* Projectile = PoolManager->GetInactiveProjectile();
        if (!Projectile)
            continue;

        // 투사체 정보 초기화 
        // 비 풀링과 다른점은 여기를 거치면서 
        // 유휴상태 해제 하고 
        // 이후 원래 호출되었던 InitProjectile 에서  모든 데이터 설정함
        Projectile->ActivateProjectile(SkillData, OwnerActor, Upgrades); // ActivateProjectile 내부에 InitProjectile 포함

        // 위치 및 회전 지정
        Projectile->SetActorLocation(Offset);
        Projectile->SetActorRotation(SpreadRot);

        // 방향 설정 (ProjectileMovementComponent → Velocity로 설정)
        Projectile->mMovement->Velocity = Dir * SkillData->InitialSpeed;
    }

    return true;
}
