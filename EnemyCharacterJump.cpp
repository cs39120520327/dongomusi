//----------------------------------------------------------
// ファイル名        ：EnemyCharacterJump.cpp
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：2026/11/18 以前の接触動作を実装
//                   ：202611/23 小野寺　プレイヤーとの接触による被ダメージ判定を
//                      カプセルコンポーネントが行えるように変更
//                      ジャンプの間隔の時間を調整してます。  
//----------------------------------------------------------


#include "EnemyCharacterJump.h"
#include "DangoPawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


// コンストラクタ
AEnemyCharacterJump::AEnemyCharacterJump()
{
   

    //敵の強さとしてサイズを設定
    m_UseTargetScale = 2.0f;

}

// ゲーム開始時
void AEnemyCharacterJump::BeginPlay()
{
    Super::BeginPlay();

    // ジャンプ設定
    GetCharacterMovement()->JumpZVelocity = JumpVerticalSpeed;
}

//ゲーム終了時、もしくは消滅時に呼ばれる
void AEnemyCharacterJump::EndPlay(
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

// 毎フレーム
void AEnemyCharacterJump::Tick(float DeltaTime)
{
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

        break;

    case ENEMY_STATE_ATTACK:    //攻撃状態
        // 攻撃処理
        AttackPlayer(DeltaTime, Direction);

        //追尾状態にする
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


// 探索処理
void AEnemyCharacterJump::SearchPlayer(float DeltaTime, FVector Direction){
    // プレイヤーが見つからなければ終了
    if (!m_pPlayerChara) { return; }

    // 追尾停止中なら終了
    if (m_bChaseStop) { return; }

    // 探索時間を加算
    m_searchIntervalCnt += DeltaTime;

    // 探索間隔に達していなければ終了
    if (m_searchIntervalCnt < m_searchInterval) { return; }

    // カウントリセット
    m_searchIntervalCnt = 0.0f;

    // それぞれの座標取得
    FVector EnemyPos = GetActorLocation();
    FVector PlayerPos = m_pPlayerChara->GetActorLocation();

    // 距離を計算
    float Distance = FVector::Dist(EnemyPos, PlayerPos);

    // 探索範囲外
    if (Distance > m_searchDistance) {
        // プレイヤー未発見
        m_bSearchResult = false;
        //追尾状態なら
        if (m_enemyState == ENEMY_STATE_CHASE)
        {
            //通常状態にする
            m_enemyState = ENEMY_STATE_NONE;
        }
        return;
    }

    // プレイヤー発見
    m_bSearchResult = true;
    //追尾状態にする
    m_enemyState = ENEMY_STATE_CHASE;
}

// 追尾処理
void AEnemyCharacterJump::ChasePlayer(float DeltaTime, FVector Direction) {
    // 探索失敗
    if (!m_pPlayerChara) { return; }

    // 接触後の停止処理
    if (m_bChaseStop) {
        //一定時間止まる
        m_chaseStopTimeCnt += DeltaTime;
        if (m_chaseStopTimeCnt >= m_chaseStopTime)
        {
            //チェイス停止フラグをおろす
            m_bChaseStop = false;
            //オーバーラップフラグをおろす
            m_bOverlapped = false;
            //追尾停止時間カウントリセットする
            m_chaseStopTimeCnt = 0.0f;
            //通常状態にする
            m_enemyState = ENEMY_STATE_NONE;
        }
        return;
    }

    // 近づきすぎたら停止
    float Distance = Direction.Size();
    if (Distance < m_chaseStopDistance) { return; }
    Direction.Normalize();

    // プレイヤーの方向を向く
    FRotator TargetRotation = Direction.Rotation();
    //Z軸方向は0に修正
    TargetRotation.Pitch = 0.0f;

    FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, m_chaseRotSpeed);

    SetActorRotation( FRotator(NewRotation.Pitch, NewRotation.Yaw, 0.0));

    // ジャンプ処理
    JumpEnemy(DeltaTime, Direction);
}

// ジャンプ処理
void AEnemyCharacterJump::JumpEnemy(float DeltaTime, FVector Direction) {
    // プレイヤーへ移動
    // ジャンプ時間を計算
    m_MoveIntervalCnt += DeltaTime;

    // CharacterMovement取得
    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (!Movement) { return; }

    // 地面にいるときだけジャンプ
    if (!Movement->IsMovingOnGround()) { return; }

    // ジャンプ間隔を確認
    if (m_MoveIntervalCnt < MoveInterval) { return; }

    // ジャンプ時間リセット
    m_MoveIntervalCnt = 0.0f;

    // ジャンプ速度
    FVector LaunchVelocity = Direction * JumpHorizontalSpeed;

    LaunchVelocity.Z = JumpVerticalSpeed;

    // プレイヤーに向かってジャンプ
    LaunchCharacter(LaunchVelocity, true, true);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Enemy Jump Chase!")
    );
}

// 攻撃ジャンプ処理
void AEnemyCharacterJump::JumpAttackEnemy(float DeltaTime, FVector Direction)
{
    // ジャンプ時間を計算
    m_MoveIntervalCnt += DeltaTime;

    // CharacterMovement取得
    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (!Movement) { return; }

    // 着地攻撃中の場合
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


        // 地面にいるときだけジャンプ
        if (!Movement->IsMovingOnGround()) { return; }

        // ジャンプ間隔を確認
        if (m_MoveIntervalCnt < MoveInterval) { return; }

        // ジャンプ時間リセット
        m_MoveIntervalCnt = 0.0f;

        Direction.Z = 0.0f;

        if (!Direction.IsNearlyZero())
        {
            Direction.Normalize();
        }

        // 攻撃ジャンプの速度
        FVector LaunchVelocity = Direction * JumpHorizontalAttackSpeed;

        LaunchVelocity.Z = JumpVerticalAttackSpeed;

        // ジャンプ開始
        LaunchCharacter(LaunchVelocity, true, true);

        m_bAttackJumpWasAirborne = true;

        return;
    }

    // 空中にいるとき
    if (m_bAttackJumpWasAirborne)
    {
        //まだ空中にいるかを確認

        //落下中になったら、重力を大きく
        if (!Movement->IsMovingOnGround() && Movement->Velocity.Z < 0.0f)
        {
            Movement->GravityScale = 3.0f;
        }
         
        //地面についてるか、速度が下向きかどうか（ジャンプした１フレーム目の誤判定を防ぐ）
        if (!Movement->IsMovingOnGround() || Movement->Velocity.Z > 0.0f)
        {
            return;
        }

        //地面に着地しているなら、着地攻撃を開始
        m_bAttackJumpWasAirborne = false;
        m_bAttacking = true;
        m_bAttackHit = false;
        m_AttackTimeCnt = 0.0f;

        //重力を戻す
        Movement->GravityScale = 1.0f;

        // 攻撃判定Boxを有効にする
        AttackHitCollision->SetCollisionEnabled(
            ECollisionEnabled::QueryOnly
        );

        UE_LOG(LogTemp, Warning, TEXT("Landing Attack Started!"));
    }
}

// 攻撃処理
void AEnemyCharacterJump::AttackPlayer(float DeltaTime, FVector Direction) {
   
    //ジャンプ攻撃
    JumpAttackEnemy(DeltaTime, Direction);

}
