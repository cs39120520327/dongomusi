//----------------------------------------------------------
// ファイル名        ：EnemySpiderThread.cpp
// 概要              ：敵キャラ（クモ）が吐き出す糸のCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/11 作成
//                   ：2026/12/18 呼び出されると前方に向かって進み続ける
//                   ：2026/12/18 プレイヤーに近づく、壁に当たる、一定時間経過で消える
//                   ：2026/12/18 消えると同時にその場にクモの巣を設置する
//                   ：
//----------------------------------------------------------

#include "EnemySpiderThread.h"
#include "DangoPawn.h"
#include "EnemySpiderNet.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

//コンストラクタ
AEnemySpiderThread::AEnemySpiderThread()
{
	PrimaryActorTick.bCanEverTick = true;

	m_pPlayerChara = nullptr;

	// コリジョンプリセットをNoCollisionに設定
	GetMesh()->SetCollisionProfileName(TEXT("NoCollision"));

	// マップに配置した場合・SpawnActorで生成した場合の両方でAIをPossess
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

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


	// 移動速度
	GetCharacterMovement()->MaxWalkSpeed = 300.0f;

	// 重力
	GetCharacterMovement()->GravityScale = 1.0f;

	// ジャンプ力
	GetCharacterMovement()->JumpZVelocity = 450.0f;
}

//ゲームスタート時、もしくは生成時に呼ばれる
void AEnemySpiderThread::BeginPlay()
{
	Super::BeginPlay();

	// 移動速度を設定
	GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;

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
			&AEnemySpiderThread::OnHit
		);

	}


	// 攻撃範囲の接触イベント登録
	AttackRangeCollision->OnComponentBeginOverlap.AddDynamic(
		this,
		&AEnemySpiderThread::OnAttackRangeOverlap
	);

	// 攻撃当たり判定の接触イベント登録
	AttackHitCollision->OnComponentBeginOverlap.AddDynamic(
		this,
		&AEnemySpiderThread::OnAttackHitOverlap
	);


	// 移動設定
	//GetCharacterMovement()->MaxWalkSpeed = EnemyMoveSpeed;

	//// CharacterMovementによる通常移動を停止
	//GetCharacterMovement()->StopMovementImmediately();
	//GetCharacterMovement()->DisableMovement();

	//// 重力を無効にする
	//GetCharacterMovement()->GravityScale = 0.0f;
}

//ゲーム終了時、もしくは消滅時に呼ばれる
void AEnemySpiderThread::EndPlay(
	const EEndPlayReason::Type EndPlayReason)
{
	// Destroyによる消滅の場合だけ蜘蛛の巣を生成
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		// 蜘蛛の巣を生成
		SpawnNet();
	}

	Super::EndPlay(EndPlayReason);
}

// 毎フレームの更新処理
void AEnemySpiderThread::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 発射方向が設定されていなければ終了
	if (MoveDirection.IsNearlyZero())
	{
		return;
	}

	// 生存時間を加算
	ThreadLifeTimeCnt += DeltaTime;

	// 一定時間経過したら消滅
	if (ThreadLifeTimeCnt >= ThreadLifeTime)
	{
		Destroy();
		return;
	}

	// 1フレーム分の移動量
	FVector MoveAmount =
		MoveDirection * EnemyMoveSpeed * DeltaTime;

	// 発射方向へ直進
	FHitResult Hit;

	AddActorWorldOffset(
		MoveAmount,
		true,
		&Hit
	);

	// 壁などにブロックされた場合は消滅
	if (Hit.bBlockingHit)
	{
		Destroy();
	}
}
//探索処理
void AEnemySpiderThread::SearchPlayer(float DeltaTime, FVector Direction)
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
		return;
	}

	// プレイヤー発見
	m_bSearchResult = true;
}

// プレイヤーへの追跡処理
void AEnemySpiderThread::ChasePlayer(float DeltaTime, FVector Direction)
{
	// 探索失敗
	if (!m_pPlayerChara) { return; }

	// プレイヤーが探索範囲外なら追跡しない
	if (!m_bSearchResult) { return; }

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
void AEnemySpiderThread::UpdateMoving(float DeltaTime, FVector Direction)
{
	// 空中方向への移動を無効にする
	Direction.Z = 0.0f;

	// 移動方向を正規化
	Direction.Normalize();

	// 地面を歩いてプレイヤーへ移動
	AddMovementInput(Direction, 1.0f);
}



//void AEnemySpiderThread::SpawnEnemyOnDeath()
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
void AEnemySpiderThread::OnHit(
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


}


// 攻撃判定との接触
void AEnemySpiderThread::OnAttackRangeOverlap(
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

	//消滅
	Destroy();

}

//攻撃の当たり判定
void AEnemySpiderThread::OnAttackHitOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{

	// プレイヤー以外は無視
	if (!m_pPlayerChara || OtherActor != m_pPlayerChara) { return; }



	UE_LOG(LogTemp, Warning, TEXT("Landing Attack Hit!"));
}

// 糸の発射方向を設定
void AEnemySpiderThread::SetMoveDirection(FVector Direction)
{
	// 発射方向を正規化
	MoveDirection = Direction.GetSafeNormal();

	// 糸の向きを発射方向に合わせる
	if (!MoveDirection.IsNearlyZero())
	{
		SetActorRotation(MoveDirection.Rotation());
	}
}

// 蜘蛛の巣を生成
void AEnemySpiderThread::SpawnNet()
{
	// クラスが設定されていない場合
	if (!NetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("NetClass is not set!"));
		return;
	}

	UWorld* World = GetWorld();

	if (!World) { return; }

	// 糸が消滅する現在位置
	FVector SpawnLocation = GetActorLocation();

	// 糸の向きを引き継ぐ
	FRotator SpawnRotation = GetActorRotation();

	// 蜘蛛の巣を生成
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();

	World->SpawnActor<AEnemySpiderNet>(
		NetClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);
}