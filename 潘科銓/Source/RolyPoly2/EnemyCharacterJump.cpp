//----------------------------------------------------------
// ファイル名        ：EnemyCharacterJump.cpp
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：2026/11/18 以前の接触動作を実装
//                   ：202611/23 小野寺　プレイヤーとの接触による被ダメージ判定を
//                      カプセルコンポーネントが行えるように変更
//                      ジャンプの間隔の時間を調整してます。
//                   ：2026/11/27 スポーン直後に移動モードがNoneになる問題を修正
//                   ：2026/12/02 1つ目のメッシュ・ダメージクールタイム・撃破通知を追加
//----------------------------------------------------------


#include "EnemyCharacterJump.h"
#include "DangoPawn.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// コンストラクタ
AEnemyCharacterJump::AEnemyCharacterJump()
{
    PrimaryActorTick.bCanEverTick = true;

    m_pPlayerChara = nullptr;

    //通常状態にする
    m_enemyState = ENEMY_STATE_NONE;

    // メッシュを生成（1つ目から追加）
    m_pMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pMesh"));
    if (m_pMesh != nullptr)
    {
        m_pMesh->SetupAttachment(RootComponent);
    }

    // 攻撃判定を作成
    AttackCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("AttackCollision")
        );

    if (AttackCollision)
    {
        // 敵のルートに取り付ける
        AttackCollision->SetupAttachment(RootComponent);

        // 攻撃判定の位置
        AttackCollision->SetRelativeLocation(
            FVector(150.0f, 0.0f, 0.0f)
        );

        // 攻撃判定の大きさ
        AttackCollision->SetBoxExtent(
            FVector(150.0f, 150.0f, 50.0f)
        );

        // Overlap設定
        AttackCollision->SetCollisionEnabled(
            ECollisionEnabled::QueryOnly
        );

        AttackCollision->SetCollisionObjectType(
            ECC_WorldDynamic
        );

        AttackCollision->SetCollisionResponseToAllChannels(
            ECR_Ignore
        );

        AttackCollision->SetCollisionResponseToChannel(
            ECC_Pawn,
            ECR_Overlap
        );

        AttackCollision->SetGenerateOverlapEvents(true);
    }

    // 着地時の攻撃判定Boxを作成
    LandingAttackCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("LandingAttackCollision")
        );

    if (LandingAttackCollision)
    {
        // 敵のルートに取り付ける
        LandingAttackCollision->SetupAttachment(RootComponent);

        // 敵の足元付近に配置
        LandingAttackCollision->SetRelativeLocation(
            FVector(0.0f, 0.0f, -70.0f)
        );

        // 攻撃範囲
        LandingAttackCollision->SetBoxExtent(
            FVector(300.0f, 250.0f, 50.0f)
        );

        // PawnとのOverlap設定
        LandingAttackCollision->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );

        LandingAttackCollision->SetCollisionObjectType(ECC_WorldDynamic);

        LandingAttackCollision->SetCollisionResponseToAllChannels(ECR_Ignore);

        LandingAttackCollision->SetCollisionResponseToChannel(
            ECC_Pawn,
            ECR_Overlap
        );

        LandingAttackCollision->SetGenerateOverlapEvents(true);
    }

    m_bAttackJumpStarted = false;
    m_bAttackJumpWasAirborne = false;

    //仮：大きさ強さの設定
    m_UseTargetScale = 2.0f;
}


// ゲーム開始時
void AEnemyCharacterJump::BeginPlay()
{
    Super::BeginPlay();

    // プレイヤー取得
    APawn* Player =
        UGameplayStatics::GetPlayerPawn(this, 0);

    if (Player)
    {
        m_pPlayerChara = Cast<ADangoPawn>(Player);
    }

    if (!m_pPlayerChara)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Player Not Found or Cast Failed")
        );
    }

    //カプセルコンポーネントを取得
    if (UCapsuleComponent* CapsuleComp = GetCapsuleComponent())
    {
        //ヒットイベントをONにする
        CapsuleComp->SetNotifyRigidBodyCollision(true);

        //プレイヤーとの接触イベント登録
        CapsuleComp->OnComponentHit.AddDynamic(
            this,
            &AEnemyCharacterJump::OnHit
        );
    }

    // 攻撃範囲の接触イベント登録
    AttackCollision->OnComponentBeginOverlap.AddDynamic(
        this,
        &AEnemyCharacterJump::OnAttackOverlap
    );

    // 着地攻撃の接触イベント登録
    LandingAttackCollision->OnComponentBeginOverlap.AddDynamic(
        this,
        &AEnemyCharacterJump::OnLandingAttackOverlap
    );

    //通常状態にする
    m_enemyState = ENEMY_STATE_NONE;

    // 移動設定
    GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;

    // ジャンプ設定
    GetCharacterMovement()->JumpZVelocity = JumpVerticalSpeed;

    // スポーン直後に移動モードがNoneのままになるのを防ぐ
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    // 動かない敵の場合
    if (m_bStillEnemy)
    {
        GetCharacterMovement()->StopMovementImmediately();

        // 移動速度を0にする
        GetCharacterMovement()->MaxWalkSpeed = 0.0f;

        // ジャンプ速度を0にする
        GetCharacterMovement()->JumpZVelocity = 0.0f;
    }
    else
    {
        // 通常の敵の移動設定
        GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;
        GetCharacterMovement()->JumpZVelocity = JumpVerticalSpeed;
    }
}


// 毎フレーム
void AEnemyCharacterJump::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // プレイヤーが取得できていない場合は処理しない
    if (!m_pPlayerChara) { return; }

    // ダメージを受けている場合、クールタイムを更新（1つ目から追加）
    if (bIsDamaged)
    {
        DamageTimer += DeltaTime;

        if (DamageTimer >= DamageCoolTime)
        {
            bIsDamaged = false;
            DamageTimer = 0.0f;
        }
    }

    // 動かない敵の場合
    if (m_bStillEnemy)
    {
        FVector Direction =
            m_pPlayerChara->GetActorLocation() - GetActorLocation();

        Direction.Z = 0.0f;

        if (!Direction.IsNearlyZero())
        {
            FRotator TargetRotation = Direction.Rotation();

            SetActorRotation(
                FRotator(0.0f, TargetRotation.Yaw, 0.0f)
            );
        }

        return;
    }

    // 以下は通常の敵の処理
    FVector EnemyPos = GetActorLocation();
    FVector PlayerPos = m_pPlayerChara->GetActorLocation();

    FVector Direction = PlayerPos - EnemyPos;

    switch (m_enemyState)
    {
    case ENEMY_STATE_NONE:
        UpdateSearch(DeltaTime);
        break;

    case ENEMY_STATE_CHASE:
        UpdateSearch(DeltaTime);
        UpdateChase(DeltaTime, Direction);
        break;

    case ENEMY_STATE_ATTACK:
        JumpAttackEnemy(DeltaTime, Direction);
        break;

    case ENEMY_STATE_DESTROY:
        UpdateDestroyState(DeltaTime);
        break;

    default:
        break;
    }
}


// 探索処理
void AEnemyCharacterJump::UpdateSearch(float DeltaTime)
{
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
    if (Distance > m_searchDistance)
    {
        // プレイヤー未発見
        m_bSearchResult = false;

        //追尾状態なら通常状態にする
        if (m_enemyState == ENEMY_STATE_CHASE)
        {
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
void AEnemyCharacterJump::UpdateChase(float DeltaTime, FVector Direction)
{
    // プレイヤーがいなければ終了
    if (!m_pPlayerChara) { return; }

    // 接触後の停止処理
    if (m_bChaseStop)
    {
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

    // 高さの差を無視
    Direction.Z = 0.0f;

    // 近づきすぎたら停止
    float Distance = Direction.Size();
    if (Distance < m_chaseStopDistance) { return; }
    Direction.Normalize();

    // プレイヤーの方向を向く
    FRotator TargetRotation = Direction.Rotation();

    FRotator NewRotation = FMath::RInterpTo(
        GetActorRotation(), TargetRotation, DeltaTime, m_chaseRotSpeed);

    SetActorRotation(FRotator(0.0f, NewRotation.Yaw, 0.0f));

    // ジャンプ処理
    JumpEnemy(DeltaTime, Direction);
}


// ジャンプ処理
void AEnemyCharacterJump::JumpEnemy(float DeltaTime, FVector Direction)
{
    // CharacterMovement取得
    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (!Movement) { return; }

    // ジャンプ時間を計算
    m_jumpIntervalCnt += DeltaTime;

    // 地面にいるときだけジャンプ
    if (!Movement->IsMovingOnGround()) { return; }

    // ジャンプ間隔を確認
    if (m_jumpIntervalCnt < JumpInterval) { return; }

    // ジャンプ時間リセット
    m_jumpIntervalCnt = 0.0f;

    // ジャンプ速度
    FVector LaunchVelocity = Direction * JumpHorizontalSpeed;

    LaunchVelocity.Z = JumpVerticalSpeed;

    // プレイヤーに向かってジャンプ
    LaunchCharacter(LaunchVelocity, true, true);
}


// 攻撃ジャンプ処理
void AEnemyCharacterJump::JumpAttackEnemy(float DeltaTime, FVector Direction)
{
    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (!Movement) { return; }

    // 着地攻撃中の場合
    if (m_bLandingAttackActive)
    {
        m_landingAttackTimeCnt += DeltaTime;

        // 攻撃判定時間が終了したら
        if (m_landingAttackTimeCnt >= LandingAttackDuration)
        {
            // Boxを無効にする
            LandingAttackCollision->SetCollisionEnabled(
                ECollisionEnabled::NoCollision
            );

            m_bLandingAttackActive = false;
            m_landingAttackTimeCnt = 0.0f;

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
    if (!m_bAttackJumpStarted)
    {
        // 地面にいるときだけジャンプ
        if (!Movement->IsMovingOnGround()) { return; }

        Direction.Z = 0.0f;

        if (!Direction.IsNearlyZero())
        {
            Direction.Normalize();

            FRotator TargetRotation = Direction.Rotation();

            SetActorRotation(
                FRotator(0.0f, TargetRotation.Yaw, 0.0f)
            );
        }

        // 攻撃ジャンプの速度
        FVector LaunchVelocity =
            Direction * JumpHorizontalAttackSpeed;

        LaunchVelocity.Z = JumpVerticalAttackSpeed;

        // ジャンプ開始
        LaunchCharacter(LaunchVelocity, true, true);

        m_bAttackJumpStarted = true;
        m_bAttackJumpWasAirborne = false;

        return;
    }

    // 空中にいるか確認
    if (!Movement->IsMovingOnGround())
    {
        m_bAttackJumpWasAirborne = true;
        return;
    }

    // 空中から着地した瞬間
    if (m_bAttackJumpWasAirborne)
    {
        m_bAttackJumpStarted = false;
        m_bAttackJumpWasAirborne = false;

        // 着地攻撃を開始
        m_bLandingAttackActive = true;
        m_bLandingAttackHit = false;
        m_landingAttackTimeCnt = 0.0f;

        // 攻撃判定Boxを有効にする
        LandingAttackCollision->SetCollisionEnabled(
            ECollisionEnabled::QueryOnly
        );
    }
}


// 攻撃処理
void AEnemyCharacterJump::AttackPlayer()
{
    //プレイヤーでなければ終了
    if (!m_pPlayerChara) { return; }

    // プレイヤーのサイズが1より大きい場合
    if (m_pPlayerChara->GetPlayerScale() > 1)
    {
        // プレイヤーのサイズを減らす
        m_pPlayerChara->AddPlayerScale(-1.0);
    }
}


//プレイヤーとの接触判定
void AEnemyCharacterJump::OnHit(
    UPrimitiveComponent* HitComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    FVector NormalImpulse,
    const FHitResult& Hit)
{
    // 相手が存在するか確認
    if (!OtherActor) { return; }

    // プレイヤー以外は無視
    if (!OtherActor->ActorHasTag("Player")) { return; }

    // プレイヤーが取得できていなければ終了
    if (!m_pPlayerChara) { return; }

    // ダメージクールタイム中なら処理しない（1つ目から追加）
    if (bIsDamaged) { return; }

    // プレイヤーの攻撃力を確認
    if (m_pPlayerChara->GetPlayerAttack() >= 5)
    {
        // ダメージを受けた状態にする（1つ目から追加）
        bIsDamaged = true;
        DamageTimer = 0.0f;

        UCapsuleComponent* CapsuleComp = GetCapsuleComponent();

        //物理演算をこの時だけONにする
        CapsuleComp->SetSimulatePhysics(true);

        //物理の回転ロックを設定（X軸だけ回転を許可し、Y・Z軸を固定）
        CapsuleComp->BodyInstance.bLockXRotation = true;
        CapsuleComp->BodyInstance.bLockYRotation = false;
        CapsuleComp->BodyInstance.bLockZRotation = true;

        //設定を物理エンジンに反映させる
        CapsuleComp->BodyInstance.SetDOFLock(EDOFMode::SixDOF);

        //モノを破壊できるように、CanDestroyタグを追加
        Tags.Add("CanDestroy");

        //衝突面の法線を取得
        FVector Normal = Hit.Normal;
        //Z軸のベクトルを0にする
        Normal.Z = 0.0f;
        //法線ベクトルを衝撃ベクトルに変換
        FVector Impulse = Normal.GetSafeNormal() * 3000.0f;

        GetCapsuleComponent()->SetPhysicsLinearVelocity(Impulse);

        // 縦回転を加える
        GetCapsuleComponent()->AddTorqueInRadians(
            FVector(0.0f, 2000.0f, 0.0f),
            NAME_None,
            true
        );

        //消滅状態に移行
        m_enemyState = ENEMY_STATE_DESTROY;

        // 敵を倒したことをマネージャーに通知（1つ目から追加）
        if (m_pEnemyMng)
        {
            m_pEnemyMng->OnEnemyKilled();
        }
    }
}


// 攻撃判定との接触
void AEnemyCharacterJump::OnAttackOverlap(
    UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult
)
{
    // 相手が存在するか確認
    if (!OtherActor) { return; }

    // すでに接触している場合
    if (m_bOverlapped) { return; }

    // プレイヤー以外は無視
    if (!m_pPlayerChara) { return; }
    if (OtherActor != m_pPlayerChara) { return; }

    // 接触フラグ
    m_bOverlapped = true;
    // 追尾停止
    m_bChaseStop = true;
    // カウントリセット
    m_chaseStopTimeCnt = 0.0f;
    // 攻撃状態にする
    m_enemyState = ENEMY_STATE_ATTACK;
}


// 着地時の攻撃判定
void AEnemyCharacterJump::OnLandingAttackOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    // 攻撃中でなければ終了
    if (!m_bLandingAttackActive) { return; }

    // すでに攻撃を当てていたら終了
    if (m_bLandingAttackHit) { return; }

    // プレイヤー以外は無視
    if (!m_pPlayerChara || OtherActor != m_pPlayerChara) { return; }

    // 攻撃済みにする
    m_bLandingAttackHit = true;

    // プレイヤーに攻撃
    AttackPlayer();
}
