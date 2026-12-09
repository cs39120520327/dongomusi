//----------------------------------------------------------
// ファイル名        ：EnemyCharacterBase.cpp
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：2026/11/27 敵の総数を数えるため、生成時に加算。消滅時に減算。
//                   ：
//----------------------------------------------------------

#include "EnemyCharacterBase.h"
#include "DangoPawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

//コンストラクタ
AEnemyCharacterBase::AEnemyCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	m_pPlayerChara = nullptr;

	//通常状態にする
	m_enemyState = ENEMY_STATE_NONE;

	//メッシュを生成
	m_pMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("m_pMesh"));
	//メッシュが生成されたら
	if (m_pMesh != NULL)
	{
		m_pMesh->SetupAttachment(RootComponent);
	}

	// 攻撃範囲を作成
	AttackRangeCollision =
		CreateDefaultSubobject<UBoxComponent>(
			TEXT("AttackRangeCollision")
		);

	if (AttackRangeCollision)
	{
		// 敵のルートに取り付ける
		AttackRangeCollision->SetupAttachment(RootComponent);

		// 攻撃判定の位置
		AttackRangeCollision->SetRelativeLocation(
			FVector(150.0f, 0.0f, 0.0f)
		);

		// 攻撃判定の大きさ
		AttackRangeCollision->SetBoxExtent(
			FVector(150.0f, 150.0f, 50.0f)
		);

		// Overlap設定（重なりのみ行うようにする）
		AttackRangeCollision->SetCollisionEnabled(
			ECollisionEnabled::QueryOnly
		);

		//オブジェクトタイプをworldDynamicに設定
		AttackRangeCollision->SetCollisionObjectType(
			ECC_WorldDynamic
		);

		//当たり判定を一度すべて無視に設定
		AttackRangeCollision->SetCollisionResponseToAllChannels(
			ECR_Ignore
		);

		//オブジェクトタイプがPawnに設定されたオブジェクトのみ判定させる
		AttackRangeCollision->SetCollisionResponseToChannel(
			ECC_Pawn,
			ECR_Overlap
		);

		//イベントをOnにする
		AttackRangeCollision->SetGenerateOverlapEvents(true);
	}

	//攻撃当たり判定Boxを作成
	AttackHitCollision =
		CreateDefaultSubobject<UBoxComponent>(
			TEXT("LandingAttackCollision")
		);

	if (AttackHitCollision)
	{
		// 敵のルートに取り付ける
		AttackHitCollision->SetupAttachment(RootComponent);

		// 敵の足元付近に配置
		AttackHitCollision->SetRelativeLocation(
			FVector(0.0f, 0.0f, -70.0f)
		);

		// 攻撃範囲
		AttackHitCollision->SetBoxExtent(
			FVector(300.0f, 250.0f, 50.0f)
		);

		// PawnとのOverlap設定
		AttackHitCollision->SetCollisionEnabled(
			ECollisionEnabled::NoCollision
		);

		AttackHitCollision->SetCollisionObjectType(ECC_WorldDynamic);

		AttackHitCollision->SetCollisionResponseToAllChannels(ECR_Ignore);

		AttackHitCollision->SetCollisionResponseToChannel(
			ECC_Pawn,
			ECR_Overlap
		);

		AttackHitCollision->SetGenerateOverlapEvents(true);
	}

	m_bAttacking = false;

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
			&AEnemyCharacterBase::OnHit
		);

	}


	// 攻撃範囲の接触イベント登録
	AttackRangeCollision->OnComponentBeginOverlap.AddDynamic(
		this,
		&AEnemyCharacterBase::OnAttackRangeOverlap
	);

	// 攻撃当たり判定の接触イベント登録
	AttackHitCollision->OnComponentBeginOverlap.AddDynamic(
		this,
		&AEnemyCharacterBase::OnAttackHitOverlap
	);


	//通常状態にする
	m_enemyState = ENEMY_STATE_NONE;

	// 移動設定
	GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;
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

//探索処理
void AEnemyCharacterBase::SearchPlayer(float DeltaTime, FVector Direction)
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

// プレイヤーへの追跡処理
void AEnemyCharacterBase::ChasePlayer(float DeltaTime, FVector Direction)
{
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

	SetActorRotation(FRotator(NewRotation.Pitch, NewRotation.Yaw, 0.0));

	UpdateMoving(DeltaTime, Direction);
}

//移動更新処理
void AEnemyCharacterBase::UpdateMoving(float DeltaTime, FVector Direction)
{
	// 子クラスで処理を実装する
}

// プレイヤーへの攻撃処理
void AEnemyCharacterBase::AttackPlayer(float DeltaTime, FVector Direction)
{
	// 子クラスで攻撃処理を実装する
}

//プレイヤーへの特殊攻撃処理
void AEnemyCharacterBase::UniqueAttackPlayer(float DeltaTime, FVector Direction)
{
	// 子クラスで攻撃処理を実装する
}

//ダメージを与える処理
void AEnemyCharacterBase::ApplyDamage()
{
	//プレイヤー出なければ
	if (!m_pPlayerChara) { return; }

	// プレイヤーのサイズが1以上の場合
	if (m_pPlayerChara->GetPlayerScale() >= 1) {
		// プレイヤーのサイズEXPを減らす
		m_pPlayerChara->AddScaleEXP(-EnemyAttack);

		UE_LOG(
			LogTemp,
			Warning,
			TEXT("Enemy Attack!")
		);
	}

}

// ダメージを受ける処理
void AEnemyCharacterBase::ReceiveDamage(float Damage)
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
	m_DestroyTimeCnt += deltaTime;

	//後ろ方向に回転させる
	float SpinSpeed = 720.0f;
	FRotator DeltaRot(SpinSpeed * deltaTime, 0.0f, 0.0f);

	// メッシュだけ回転
	if (m_pMesh)
	{
		m_pMesh->AddLocalRotation(DeltaRot);
	}

	//猶予時間を過ぎたら消滅する
	if (m_DestroyTimeCnt > DestroyTime)
	{
		// 指定した敵を生成
		//SpawnEnemyOnDeath();

		// 自分を消す
		Destroy();
	}
}

//void AEnemyCharacterBase::SpawnEnemyOnDeath()
//{
//    // 二重生成を防止
//    if (bHasSpawnedEnemy)
//    {
//        return;
//    }
//
//    bHasSpawnedEnemy = true;
//
//    // 生成する敵が設定されていない場合
//    if (!EnemyToSpawn)
//    {
//        return;
//    }
//
//    UWorld* World = GetWorld();
//
//    if (!World)
//    {
//        return;
//    }
//
//    UEnemyMng* EnemyMng =
//        World->GetSubsystem<UEnemyMng>();
//
//    if (!EnemyMng)
//    {
//        return;
//    }
//
//    // 自分の位置を基準に生成位置を決める
//    FVector SpawnLocation =
//        GetActorLocation() + SpawnOffset;
//
//    FRotator SpawnRotation =
//        GetActorRotation();
//
//    // 指定した敵を生成
//    EnemyMng->SpawnEnemy(
//        EnemyToSpawn,
//        SpawnLocation,
//        SpawnRotation
//    );
//}

//プレイヤーとの接触判定
void AEnemyCharacterBase::OnHit(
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

	//ダメージ状態なら無視
	if (bIsDamaged) { return; }

	//プレイヤーがダメージを負うほどの速度を持っているか
	if (m_pPlayerChara->GetPlayerVelocity() < MinDamageSpeed) { return; }
	
	//ダメージを受けているに変更
	bIsDamaged = true;

	//HPを減らす
	EnemyHP -= m_pPlayerChara->GetPlayerTotalPower();

	if (EnemyHP <= 0.0f)
	{
		UCapsuleComponent* CapsuleComp = GetCapsuleComponent();

		//物理演算をこの時だけONにする
		CapsuleComp->SetSimulatePhysics(true);

		FVector EnemyPos = GetActorLocation();
		FVector PlayerPos = m_pPlayerChara->GetActorLocation();
		// プレイヤーの方向と距離を示すベクトル
		FVector Direction = PlayerPos - EnemyPos;
		//Z軸方向は0にする
		Direction.Z = 0.0;

		// プレイヤーの方向を向く
		SetActorRotation(Direction.Rotation());

		//物理の回転ロックを設定
		CapsuleComp->BodyInstance.bLockXRotation = true;
		CapsuleComp->BodyInstance.bLockYRotation = true;
		CapsuleComp->BodyInstance.bLockZRotation = true;

		//設定を物理エンジンに反映させる
		CapsuleComp->BodyInstance.SetDOFLock(EDOFMode::SixDOF);

		//モノを破壊できるように、CanDestroyタグを追加
		Tags.Add("CanDestroy");

		//衝突面の法線を取得
		FVector Normal = Hit.Normal;
		//Z軸のベクトルを少しだけ上にする
		Normal.Z = 0.2f;
		//法線ベクトルを衝撃ベクトルに変換

		//衝撃の倍率
		float ImpulseStrength = FMath::Clamp((NormalImpulse.Size() / 100.0f), 1500.0f, 5000.0f);
		//衝撃を計算
		FVector Impulse = Normal.GetSafeNormal() * ImpulseStrength;
		//衝撃を与える
		GetCapsuleComponent()->SetPhysicsLinearVelocity(Impulse);

		//入力の表示
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.0f,
			FColor::Green,
			FString::Printf(TEXT("ImpulseStrength: %f"), ImpulseStrength)
		);

		//// 縦回転を加える
		//GetCapsuleComponent()->AddTorqueInRadians(
		//	FVector(0.0f, 2000.0f, 0.0f),
		//	NAME_None,
		//	true
		//);

		//消滅状態に移行
		m_enemyState = ENEMY_STATE_DESTROY;

		//倒されたことをマネージャに伝える
		m_pEnemyMng->OnEnemyKilled();
	}

}


// 攻撃判定との接触
void AEnemyCharacterBase::OnAttackRangeOverlap(
	UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult
) {
	// 相手が存在するか確認
	if (!OtherActor) { return; }

	// プレイヤー以外は無視
	if (OtherActor != m_pPlayerChara) { return; }
	if (!m_pPlayerChara) { return; }

	// 接触フラグ
	m_bOverlapped = true;
	// 追尾停止
	m_bChaseStop = true;
	// カウントリセット
	m_chaseStopTimeCnt = 0.0f;

	//消滅状態でないなら、攻撃状態にする
	if (m_enemyState != ENEMY_STATE_DESTROY)
	{
		m_enemyState = ENEMY_STATE_ATTACK;
	}

}

//攻撃の当たり判定
void AEnemyCharacterBase::OnAttackHitOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	// 攻撃中でなければ終了
	if (!m_bAttacking) { return; }

	// すでに攻撃を当てていたら終了
	if (m_bAttackHit) { return; }

	// プレイヤー以外は無視
	if (!m_pPlayerChara || OtherActor != m_pPlayerChara) { return; }

	// 攻撃済みにする
	m_bAttackHit = true;

	// プレイヤーにダメージを与える
	ApplyDamage();

	//プレイヤーにノックバックを与えるためのノックバックベクトル(高さは無視)
	FVector KnockbackVec = (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
	FVector KnockbackPower = KnockbackVec * KnockbackStrength + FVector(0.f, 0.f, 500.0f);
	OtherComp->AddImpulse(KnockbackPower, NAME_None, true);

	UE_LOG(LogTemp, Warning, TEXT("Landing Attack Hit!"));
}