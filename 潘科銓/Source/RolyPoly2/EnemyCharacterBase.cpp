//----------------------------------------------------------
// ファイル名        ：EnemyCharacterBase.cpp
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：
//----------------------------------------------------------

#include "EnemyCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyCharacterBase::AEnemyCharacterBase()
{
    PrimaryActorTick.bCanEverTick = true;

    // 移動速度
    GetCharacterMovement()->MaxWalkSpeed = 300.0f;

    // 重力
    GetCharacterMovement()->GravityScale = 1.0f;

    // ジャンプ力
    GetCharacterMovement()->JumpZVelocity = 450.0f;
}

void AEnemyCharacterBase::BeginPlay()
{
    Super::BeginPlay();

    // 移動速度を設定
    GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;
}

void AEnemyCharacterBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AEnemyCharacterBase::ChasePlayer(float DeltaTime)
{
    // 子クラスで追跡処理を実装する
}

void AEnemyCharacterBase::AttackPlayer()
{
    // 子クラスで攻撃処理を実装する
}

void AEnemyCharacterBase::ReceiveEnemyDamage(float Damage)
{
    EnemyHP -= Damage;

    //HPが０未満にならないようにする
    if (EnemyHP <= 0.0f)
    {
        EnemyHP = 0.0f;
    }
}

void AEnemyCharacterBase::UpdateDestroyState(float deltaTime)
{
    //時間を計測する
    DestroyTimer += deltaTime;

    //猶予時間を過ぎたら消滅する
    if (DestroyTimer > DestroyTime)
    {
        Destroy();
    }
}

