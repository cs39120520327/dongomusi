//----------------------------------------------------------
// ファイル名        ：EnemySpider.cpp
// 概要              ：敵キャラのクモ（糸を吐き、速度を妨害）
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/09 作成　
//                   ：2026/12/18 一定時間プレイヤーを追跡すると、糸を吐き出す
//                   ：2026/12/18 プレイヤーに近づくと、前方に飛びつき、攻撃
//                   ：
//----------------------------------------------------------


#include "EnemySpider.h"
#include "DangoPawn.h"
#include "EnemySpiderThread.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

//コンストラクタ
AEnemySpider::AEnemySpider() 
{

    //移動の間隔変更
    MoveInterval = 1.0f;

    //敵の強さとしてサイズを設定
    m_UseTargetScale = 2.0f;

    // 地面に沿って移動
    GetCharacterMovement()->bOrientRotationToMovement = true;

    // 移動速度
    GetCharacterMovement()->MaxWalkSpeed = 200.0f;

    // 重力
    GetCharacterMovement()->GravityScale = 1.0f;

    // ジャンプ力
    GetCharacterMovement()->JumpZVelocity = 450.0f;

}

// ゲーム開始時、または生成時に呼ばれる処理
void AEnemySpider::BeginPlay() {
    Super::BeginPlay();


}

//ゲーム終了時、もしくは消滅時に呼ばれる
void AEnemySpider::EndPlay(const EEndPlayReason::Type EndPlayReason) {



    Super::EndPlay(EndPlayReason);
}


    
// 毎フレームの更新処理
void AEnemySpider::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);

    // プレイヤーが取得できていない場合は処理しない
    if (!m_pPlayerChara) { return; }

    //もしダメージを受けている状態なら、ダメージクールタイムを減らす
    if (bIsDamaged)
    {
        m_DamageTimeCnt += DeltaTime;

        //もしクールタイムが設定時間になったら、ダメージ状態を解除
        if (m_DamageTimeCnt >= DamageInterval)
        {
            bIsDamaged = false;
            //クールタイムもリセット
            m_DamageTimeCnt = 0.0f;
        }
    }

    // 座標取得
    FVector EnemyPos = GetActorLocation();
    FVector PlayerPos = m_pPlayerChara->GetActorLocation();

    // プレイヤーの方向と距離を示すベクトル
    FVector Direction = PlayerPos - EnemyPos;

    //状態処理
    switch (m_enemyState)
    {
    case ENEMY_STATE_NONE:    //通常状態
        //探索処理
        SearchPlayer(DeltaTime, Direction);

        break;

    case ENEMY_STATE_CHASE:    //追尾状態
        //探索処理
        SearchPlayer(DeltaTime, Direction);
        //追尾処理
        ChasePlayer(DeltaTime, Direction);

        m_bSpiderThreadCnt += DeltaTime;

        if (m_bSpiderThreadInterval < m_bSpiderThreadCnt) {
            //糸吐き
            UniqueAttackPlayer(DeltaTime, Direction);

            //カウントリセット
            m_bSpiderThreadCnt = 0.0f;
        }
        break;

    case ENEMY_STATE_ATTACK:    //攻撃状態
        // 攻撃処理
        AttackPlayer(DeltaTime, Direction);

        ////追尾状態にする
        //m_enemyState = ENEMY_STATE_CHASE;
        break;

    case ENEMY_STATE_DESTROY:    //消滅状態
        //Destroy用の更新処理を呼ぶ
        UpdateDestroyState(DeltaTime);
        break;

    default:

        break;
    }
}

// 移動更新処理
void AEnemySpider::UpdateMoving(float DeltaTime, FVector Direction)
{
    // 空中方向への移動を無効にする
    Direction.Z = 0.0f;

    // 移動方向を正規化
    Direction.Normalize();

    // 地面を歩いてプレイヤーへ移動
    AddMovementInput(Direction, 1.0f);
}

// 攻撃処理
void AEnemySpider::AttackPlayer(float DeltaTime, FVector Direction) {

    // 攻撃中の場合
    if (m_bAttacking)
    {
        m_AttackTimeCnt += DeltaTime;

        // 攻撃判定時間が終了したら
        if (m_AttackTimeCnt >= AttackDuration)
        {
            // Boxを無効にする
            AttackHitCollision->SetCollisionEnabled(
                ECollisionEnabled::NoCollision
            );

            m_bAttacking = false;
            m_AttackTimeCnt = 0.0f;

            // 追尾停止を解除
            m_bChaseStop = false;
            m_bOverlapped = false;
            m_chaseStopTimeCnt = 0.0f;

            // 追尾状態に戻す
            m_enemyState = ENEMY_STATE_CHASE;
        }
        return;
    }

    // まだジャンプしていない場合
    if (!m_bAttackJumpWasAirborne)
    {
        // プレイヤーの方向を向く
        FRotator TargetRotation = Direction.Rotation();
        //Z軸方向は0に修正
        TargetRotation.Pitch = 0.0f;
        //なめらかに回転させる
        FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, m_chaseRotSpeed);
        //回転
        SetActorRotation(FRotator(0.0, NewRotation.Yaw, 0.0));


        // ジャンプ間隔を確認
        if (m_MoveIntervalCnt < MoveInterval) { 
            m_MoveIntervalCnt += DeltaTime; 
            return;
        }

        // ジャンプ時間リセット
        m_MoveIntervalCnt = 0.0f;

        Direction.Z = 0.0f;

        if (!Direction.IsNearlyZero()) { Direction.Normalize(); }


        // 攻撃ジャンプの速度
        FVector LaunchVelocity = Direction * JumpHorizontalAttackSpeed;

        LaunchVelocity.Z = JumpVerticalAttackSpeed;

        // ジャンプ開始
        LaunchCharacter(LaunchVelocity, true, true);

        m_bAttackJumpWasAirborne = true;

        return;
    }

    // ジャンプ後、着地したか確認
    if (m_bAttackJumpWasAirborne &&
        GetCharacterMovement()->IsMovingOnGround())
    {
        // 着地したので攻撃開始
        m_bAttackJumpWasAirborne = false;
        m_bAttacking = true;
        m_bAttackHit = false;
        m_AttackTimeCnt = 0.0f;

        // 攻撃判定Boxを有効にする
        AttackHitCollision->SetCollisionEnabled(
            ECollisionEnabled::QueryOnly
        );

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Spider Landing Attack Started!")
        );

    }
}

//特殊攻撃処理
void AEnemySpider::UniqueAttackPlayer(float DeltaTime, FVector Direction) {
    // プレイヤーがいなければ終了
    if (!m_pPlayerChara) { return; }

    // 糸を生成
    SpawnThread();

    // 追尾停止を解除
    m_bChaseStop = false;
    m_bOverlapped = false;
    m_chaseStopTimeCnt = 0.0f;

    // 追跡状態に戻す
    m_enemyState = ENEMY_STATE_CHASE;

}

// 糸を生成する処理
void AEnemySpider::SpawnThread()
{
    // 生成するクラスが設定されていなければ終了
    if (!ThreadClass)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("ThreadClass is not set!")
        );
        return;
    }

    UWorld* World = GetWorld();

    if (!World) { return; }

    // クモの前方に生成する
    FVector SpawnLocation =
        GetActorLocation()
        + GetActorForwardVector() * 100.0f
        + FVector(0.0f, 0.0f, 30.0f);

    // プレイヤーの方向を向かせる
    FVector Direction =
        m_pPlayerChara->GetActorLocation() - SpawnLocation;

    FRotator SpawnRotation = Direction.Rotation();

    // 生成設定
    FActorSpawnParameters SpawnParams;

    SpawnParams.Owner = this;

    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    // 糸の生成
    AEnemySpiderThread* Thread = World->SpawnActor<AEnemySpiderThread>(
        ThreadClass,
        SpawnLocation,
        SpawnRotation,
        SpawnParams
    );

    // 生成成功
    if (Thread)
    {
        // 発射方向を設定
        Thread->SetMoveDirection(Direction);
    }
}

