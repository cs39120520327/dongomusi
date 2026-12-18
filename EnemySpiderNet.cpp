//----------------------------------------------------------
// ファイル名        ：EnemySpiderNet.cpp
// 概要              ：プレイヤーが近づくと鈍足にするActorオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/11 作成
//                   ：2026/12/18 プレイヤーが範囲内に入ると鈍足を付与、範囲外に出ると元に戻る
//                   ：2026/12/18 破壊不可　一定時間で消滅
//                   ：
//----------------------------------------------------------


#include "EnemySpiderNet.h"
#include "DangoPawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

//コンストラクタ
AEnemySpiderNet::AEnemySpiderNet()
{
    PrimaryActorTick.bCanEverTick = true;

    // 蜘蛛の巣のメッシュを生成
    NetMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("NetMesh")
    );

    RootComponent = NetMesh;

    // 初期状態では衝突判定なし
    NetMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    // 鈍足範囲を作成
    SlowArea = CreateDefaultSubobject<USphereComponent>(
        TEXT("SlowArea")
    );

    SlowArea->SetupAttachment(RootComponent);

    // 鈍足範囲の半径
    SlowArea->SetSphereRadius(SlowAreaRadius);

    // Overlap判定を有効にする
    SlowArea->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    SlowArea->SetCollisionObjectType(ECC_WorldDynamic);

    SlowArea->SetCollisionResponseToAllChannels(ECR_Ignore);

    SlowArea->SetCollisionResponseToChannel(
        ECC_Pawn,
        ECR_Overlap
    );

    SlowArea->SetGenerateOverlapEvents(true);
}


// ゲームスタート時、もしくは生成時に呼ばれる
void AEnemySpiderNet::BeginPlay()
{
    Super::BeginPlay();

    // 鈍足範囲の半径を設定
    SlowArea->SetSphereRadius(SlowAreaRadius);

    // Overlapイベントを登録
    SlowArea->OnComponentBeginOverlap.AddDynamic(
        this,
        &AEnemySpiderNet::OnSlowAreaBeginOverlap);

    SlowArea->OnComponentEndOverlap.AddDynamic(
        this,
        &AEnemySpiderNet::OnSlowAreaEndOverlap);

    // すでに範囲内にいるプレイヤーを取得
    TArray<AActor*> OverlappingActors;

    SlowArea->GetOverlappingActors(
        OverlappingActors,
        ADangoPawn::StaticClass()
    );

    // すでに範囲内にいるプレイヤーにも鈍足を適用
    for (AActor* Actor : OverlappingActors)
    {
        if (!Actor) { continue; }

        if (!Actor->ActorHasTag("Player")) { continue; }

        ADangoPawn* Player = Cast<ADangoPawn>(Actor);

        if (!Player) { continue; }

        if (SlowedPlayers.Contains(Player)) { continue; }

        SlowedPlayers.Add(Player);
        Player->AddSlowArea();
    }
}

//ゲーム終了時、もしくは消滅時に呼ばれる
void AEnemySpiderNet::EndPlay(
    const EEndPlayReason::Type EndPlayReason)
{
    for (const TWeakObjectPtr<ADangoPawn>& Player : SlowedPlayers)
    {
        if (Player.IsValid())
        {
            Player->RemoveSlowArea();
        }
    }

    SlowedPlayers.Empty();

    Super::EndPlay(EndPlayReason);
}

//毎フレームの更新処理
void AEnemySpiderNet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    // 滞在時間を加算
    NetLifeTimeCnt += DeltaTime;

    // 一定時間経過したら消滅
    if (NetLifeTimeCnt >= NetLifeTime)
    {
        Destroy();
        return;
    }


}

// プレイヤーが範囲に入ったとき
void AEnemySpiderNet::OnSlowAreaBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OtherActor) { return; }

    // プレイヤー以外は無視
    if (!OtherActor->ActorHasTag("Player")) { return; }

    ADangoPawn* Player = Cast<ADangoPawn>(OtherActor);

    if (!Player) { return; }

    // 同じ巣での重複カウントを防止
    if (SlowedPlayers.Contains(Player)) { return; }

    // プレイヤーを鈍足状態にする
    SlowedPlayers.Add(Player);
    Player->AddSlowArea();
}

// プレイヤーが範囲から出たとき
void AEnemySpiderNet::OnSlowAreaEndOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (!OtherActor) { return; }
    
    //プレイヤーでなければ無視
    if (!OtherActor->ActorHasTag("Player")) { return; }

    ADangoPawn* Player = Cast<ADangoPawn>(OtherActor);

    if (!Player) { return; }

    if (!SlowedPlayers.Contains(Player)) { return; }

    // ここでプレイヤーの速度を元に戻す
    SlowedPlayers.Remove(Player);
    Player->RemoveSlowArea();


}