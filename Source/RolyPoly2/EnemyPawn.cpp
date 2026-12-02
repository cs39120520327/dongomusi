//----------------------------------------------------------
// ファイル名        ：EnemyChara.cpp
// 概要              ：敵キャラを制御するPawnオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/10/09 作成
//                   ：
//----------------------------------------------------------

#include "EnemyPawn.h"
#include "DangoPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"


// コンストラクタ
AEnemyPawn::AEnemyPawn()
    : m_pPlayerChara(NULL)
    , m_searchDistance(1000.0)  //探索範囲
    , m_searchInterval(1.5f)    //探索インターバル
    , m_chaseSpeed(200.0f)      //追尾速度
    , m_chaseRotSpeed(2.f)      //追尾回転速度
    , m_chaseStopDistance(80.f) //追尾停止範囲
    , m_chaseStopTime(2.f)      //追尾停止時間
    , m_hitDamage(5)            //与えるダメージ量
    , m_searchIntervalCnt(0.f)  //探索時間カウント
    , m_chaseStopTimeCnt(0.f)   //追尾停止時間カウント
    , m_bSearchResult(false)    //探索結果
    , m_bChaseStop(false)       //追尾停止フラグ
    , m_bOverlapped(false)      //プレイヤーとのオーバーラップフラグ
{
    // 毎フレームTick()を呼ぶ
    PrimaryActorTick.bCanEverTick = true;

    // Box Collisionを作成
    CollisionComponent =
        CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));

    // RootComponentに設定
    RootComponent = CollisionComponent;

    // Boxの大きさ（当たり判定）
    CollisionComponent->SetBoxExtent(FVector(50.0f, 50.0f, 50.0f));

    // Triggerとして設定
    // Overlap判定に使用する
    CollisionComponent->SetCollisionProfileName(TEXT("Trigger"));

    // Overlapイベントを発生させる
    CollisionComponent->SetGenerateOverlapEvents(true);
}


//ゲームスタート時、または生成時に呼ばれる
void AEnemyPawn::BeginPlay()
{
    Super::BeginPlay();

    // プレイヤーを検索
    TSubclassOf<AActor> findClass;findClass = AActor::StaticClass();
    TArray<AActor*> actors;

    UGameplayStatics::GetAllActorsOfClass(this->GetWorld(),findClass,actors);

    if (actors.Num() > 0) {
        for (int idx = 0; idx < actors.Num(); idx++) {
            AActor* pActor = actors[idx];

            // Playerタグを持っているか確認
            if (pActor->ActorHasTag("Player")) {
                m_pPlayerChara = Cast<ADangoPawn>(pActor);
                break;
            }
        }
    }

    if (!m_pPlayerChara) {
        UE_LOG(LogTemp,Warning,TEXT("Can't find PlayerChara"));
    }

    // プレイヤーとのOverlapイベントを登録
    CollisionComponent->OnComponentHit
        .AddDynamic(this,&AEnemyPawn::OnHit);

}


// 毎フレームの更新処理
void AEnemyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 探索処理
    UpdateSearch(DeltaTime);
    // 追尾処理
    UpdateChase(DeltaTime);
}

//各入力関係メソッドとのバインド処理
void AEnemyPawn::SetupPlayerInputComponent
     (UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);

}

// 探索処理
void AEnemyPawn::UpdateSearch(float _deltaTime) {
    // プレイヤーが見つからなければ終了
    if (!m_pPlayerChara){ return; }

    // 追尾停止中なら終了
    if (m_bChaseStop){ return; }

    // 探索時間を加算
    m_searchIntervalCnt += _deltaTime;

    // 探索間隔に達していなければ終了
    if (m_searchIntervalCnt < m_searchInterval) { return; }

    // カウントリセット
    m_searchIntervalCnt = 0.f;

    // 座標取得
    FVector thisPos = GetActorLocation();
    FVector playerPos = m_pPlayerChara->GetActorLocation();

    // 距離を計算
    double distance = (playerPos - thisPos).Length();

    // 探索範囲外
    if (distance > m_searchDistance) {
        m_bSearchResult = false;
        return;
    }

    // プレイヤーが見つかった
    m_bSearchResult = true;
}

// 追尾処理
void AEnemyPawn::UpdateChase(float _deltaTime) {
    // 探索失敗
    if (!m_bSearchResult) { return; }

    // 追尾停止中
    if (m_bChaseStop) {
        m_chaseStopTimeCnt += _deltaTime;
        if (m_chaseStopTime <= m_chaseStopTimeCnt) 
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


    // 座標取得
    FVector thisPos = GetActorLocation();
    FVector playerPos = m_pPlayerChara->GetActorLocation();

    // プレイヤーの方向と距離を示すベクトル
    FVector direction = playerPos - thisPos;

    // 近づきすぎたら停止
    if (direction.Length() < m_chaseStopDistance) { return; }

    // プレイヤーの方向を向く
    FRotator playerRot = UKismetMathLibrary::FindLookAtRotation
        (thisPos,playerPos);

    FRotator newRot = FMath::RInterpTo(GetActorRotation(),
        playerRot,_deltaTime,m_chaseRotSpeed);

    SetActorRotation(FRotator(GetActorRotation().Pitch,newRot.Yaw,
        GetActorRotation().Roll));

    // プレイヤーへ移動

    //方向ベクトルを正規化
    direction.Normalize();

    FVector newPos = thisPos + direction * m_chaseSpeed * _deltaTime;

    SetActorLocation(
        FVector(newPos.X,newPos.Y,GetActorLocation().Z));
}


// プレイヤーとの接触
void AEnemyPawn::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

    // 相手が存在するか確認
    if (!OtherActor) { return; }

    //オーバーラップフラグがすでに立っているかを確認
    if (m_bOverlapped) { return; }

    // Playerタグを持っているか確認
    if (!OtherActor->ActorHasTag("Player")) { return; }

    // プレイヤーにキャスト
    ADangoPawn* pPlayer = Cast<ADangoPawn>(OtherActor);

    if (!pPlayer) { return; }


    //敵を消す
    if (pPlayer->GetPlayerAttack() >= 5) {

        //モノを破壊できるように、CanDestroyタグを追加
        GetOwner()->Tags.Add("CanDestroy");

        //衝突面の法線を取得
        FVector Normal = Hit.Normal;
        //Z軸のベクトルを0にする
        Normal.Z = 0.0f;
        //法線ベクトルを衝撃ベクトルに変換
        FVector Impulse = Normal.GetSafeNormal() * 3000.0f;

        CollisionComponent->SetPhysicsLinearVelocity(Impulse);

        // 縦回転を加える
        CollisionComponent->AddTorqueInRadians(
            FVector(2000.0f, 0.0f, 0.0f),
            NAME_None,
            false
        );
        
        //Destroy();
    }

    //チェイスを一度停止する
    m_bChaseStop = true;

    //オーバーラップフラグを立てる
    m_bOverlapped = true;

}