//----------------------------------------------------------
// ファイル名        ：EnemyCharacterBase.cpp
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：2026/11/27 敵の総数を数えるため、生成時に加算。消滅時に減算。
//                   ：
//----------------------------------------------------------

#include "EnemyCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"

//コンストラクタ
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

//ゲームスタート時、もしくは生成時に呼ばれる
void AEnemyCharacterBase::BeginPlay()
{
    Super::BeginPlay();

    // 移動速度を設定
    GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;

    //敵数を加算
    UWorld* World = GetWorld();

    if (World)
    {
        if (m_pEnemyMng == nullptr)
        {
            m_pEnemyMng = GetWorld()->GetSubsystem<UEnemyMng>();
        }

        if (m_pEnemyMng)
        {
            m_pEnemyMng->RegisterEnemy(this);
        }
    }
}

//ゲーム終了時、もしくは消滅時に呼ばれる
void AEnemyCharacterBase::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    //敵数を減算
    UWorld* World = GetWorld();

    if (World)
    {
        UEnemyMng* EnemyMng =
            World->GetSubsystem<UEnemyMng>();

        if (EnemyMng)
        {
            EnemyMng->UnregisterEnemy(this);
        }
    }

    Super::EndPlay(EndPlayReason);
}

//毎フレームの更新処理
void AEnemyCharacterBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

// プレイヤーへの追跡処理
void AEnemyCharacterBase::ChasePlayer(float DeltaTime)
{
    // 子クラスで追跡処理を実装する
}

// プレイヤーへの攻撃処理
void AEnemyCharacterBase::AttackPlayer()
{
    // 子クラスで攻撃処理を実装する
}

// ダメージ処理
void AEnemyCharacterBase::ReceiveEnemyDamage(float Damage)
{
    EnemyHP -= Damage;

    //HPが０未満にならないようにする
    if (EnemyHP <= 0.0f)
    {
        EnemyHP = 0.0f;
    }
}

// 敵の消滅状態の更新処理
void AEnemyCharacterBase::UpdateDestroyState(float deltaTime)
{
    //時間を計測する
    DestroyTimer += deltaTime;

    //猶予時間を過ぎたら消滅する
    if (DestroyTimer > DestroyTime)
    {
        // 指定した敵を生成
        SpawnEnemyOnDeath();

        // 自分を消す
        Destroy();
    }
}

void AEnemyCharacterBase::SpawnEnemyOnDeath()
{
    // 二重生成を防止
    if (bHasSpawnedEnemy)
    {
        return;
    }

    bHasSpawnedEnemy = true;

    // 生成する敵が設定されていない場合
    if (!EnemyToSpawn)
    {
        return;
    }

    UWorld* World = GetWorld();

    if (!World)
    {
        return;
    }

    UEnemyMng* EnemyMng =
        World->GetSubsystem<UEnemyMng>();

    if (!EnemyMng)
    {
        return;
    }

    // 自分の位置を基準に生成位置を決める
    FVector SpawnLocation =
        GetActorLocation() + SpawnOffset;

    FRotator SpawnRotation =
        GetActorRotation();

    // 指定した敵を生成
    EnemyMng->SpawnEnemy(
        EnemyToSpawn,
        SpawnLocation,
        SpawnRotation
    );
}