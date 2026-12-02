//----------------------------------------------------------
// ファイル名        ：EnemyChara.cpp
// 概要              ：敵キャラを制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/10/09 作成
//                  ：
//----------------------------------------------------------

#include "EnemyCharacter.h"
#include "DangoPawn.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

//----------------------------------------------------------
// コンストラクタ
//----------------------------------------------------------
AEnemyChara::AEnemyChara()
    : m_pPlayerChara(NULL)
    , m_searchDistance(1500.0f)
    , m_searchInterval(0.1f)
    , m_chaseSpeed(800.0f)
    , m_chaseRotSpeed(2.f)
    , m_chaseStopDistance(80.f)
    , m_chaseStopTime(2.f)
    , m_hitDamage(5)
    , m_searchIntervalCnt(0.f)
    , m_chaseStopTimeCnt(0.f)
    , m_bSearchResult(false)
    , m_bChaseStop(false)
{
    PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationYaw = false;

    GetCharacterMovement()->bOrientRotationToMovement = false;

    // 移動設定
    GetCharacterMovement()->MaxWalkSpeed = m_chaseSpeed;
    GetCharacterMovement()->MaxAcceleration = 3000.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 3000.0f;
    GetCharacterMovement()->GravityScale = 1.0f;

    // 接触判定
    GetCapsuleComponent()->SetGenerateOverlapEvents(true);

    GetCapsuleComponent()->SetCollisionProfileName(
        TEXT("OverlapAllDynamic")
    );
}
//----------------------------------------------------------
// BeginPlay
//----------------------------------------------------------
void AEnemyChara::BeginPlay()
{
    Super::BeginPlay();


    //------------------------------------------------------
    // プレイヤーを検索
    //------------------------------------------------------

    TSubclassOf<AActor> findClass;

    findClass = AActor::StaticClass();

    TArray<AActor*> actors;

    UGameplayStatics::GetAllActorsOfClass(
        this->GetWorld(),
        findClass,
        actors
    );


    if (actors.Num() > 0)
    {
        for (int idx = 0; idx < actors.Num(); idx++)
        {
            AActor* pActor = actors[idx];


            // Playerタグを持っているか確認
            if (pActor->ActorHasTag("Player"))
            {
                m_pPlayerChara =
                    Cast<ADangoPawn>(pActor);

                break;
            }
        }
    }


    if (!m_pPlayerChara)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Can't find PlayerChara")
        );
    }


    //------------------------------------------------------
    // プレイヤーとのOverlapイベント
    //------------------------------------------------------

    GetCapsuleComponent()
        ->OnComponentBeginOverlap
        .AddDynamic(
            this,
            &AEnemyChara::OnOverlap
        );
}


//----------------------------------------------------------
// Tick
//----------------------------------------------------------
void AEnemyChara::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);


    // 探索
    UpdateSearch(DeltaTime);


    // 追尾
    UpdateChase(DeltaTime);
}


//----------------------------------------------------------
// 入力
//----------------------------------------------------------
void AEnemyChara::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent
)
{
    Super::SetupPlayerInputComponent(
        PlayerInputComponent
    );
}


//----------------------------------------------------------
// 探索処理
//----------------------------------------------------------
void AEnemyChara::UpdateSearch(float _deltaTime)
{
    // プレイヤーがいなければ終了
    if (!m_pPlayerChara)
    {
        return;
    }


    // 追尾停止中
    if (m_bChaseStop)
    {
        return;
    }


    // 探索時間
    m_searchIntervalCnt += _deltaTime;


    // 探索間隔に達していない
    if (m_searchIntervalCnt < m_searchInterval)
    {
        return;
    }


    // カウントリセット
    m_searchIntervalCnt = 0.f;


    // 座標取得
    FVector thisPos =
        GetActorLocation();

    FVector playerPos =
        m_pPlayerChara->GetActorLocation();


    // 距離計算
    double distance =
        (playerPos - thisPos).Length();


    // 探索範囲外
    if (distance > m_searchDistance)
    {
        m_bSearchResult = false;
        return;
    }


    // プレイヤーを発見
    m_bSearchResult = true;
}


//----------------------------------------------------------
// 追尾処理
//----------------------------------------------------------
void AEnemyChara::UpdateChase(float _deltaTime)
{
    // プレイヤーを発見していない
    if (!m_bSearchResult)
    {
        return;
    }


    // 追尾停止中
    if (m_bChaseStop)
    {
        m_chaseStopTimeCnt += _deltaTime;


        if (m_chaseStopTime <= m_chaseStopTimeCnt)
        {
            m_bChaseStop = false;
        }


        return;
    }


    // 座標取得
    FVector thisPos =
        GetActorLocation();

    FVector playerPos =
        m_pPlayerChara->GetActorLocation();


    // 距離計算
    double distance =
        (playerPos - thisPos).Length();


    // 近すぎたら停止
    if (distance < m_chaseStopDistance)
    {
        return;
    }


    //------------------------------------------------------
    // プレイヤーの方向を向く
    //------------------------------------------------------

    FRotator playerRot =
        UKismetMathLibrary::FindLookAtRotation(
            thisPos,
            playerPos
        );


    FRotator newRot =
        FMath::RInterpTo(
            GetActorRotation(),
            playerRot,
            _deltaTime,
            m_chaseRotSpeed
        );


    SetActorRotation(
        FRotator(
            GetActorRotation().Pitch,
            newRot.Yaw,
            GetActorRotation().Roll
        )
    );



    // プレイヤーへ移動
    FVector direction =
        playerPos - thisPos;

    direction.Z = 0.0f;

    direction.Normalize();

    AddMovementInput(direction, 1.0f);

}


//----------------------------------------------------------
// プレイヤーとの接触
//----------------------------------------------------------
void AEnemyChara::OnOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    // 相手がいない
    if (!OtherActor)
    {
        return;
    }


    // Playerタグを持っていない
    if (!OtherActor->ActorHasTag("Player"))
    {
        return;
    }


    // プレイヤーにキャスト
    ADangoPawn* pPlayer =
        Cast<ADangoPawn>(OtherActor);


    if (!pPlayer)
    {
        return;
    }


    //------------------------------------------------------
    // 敵を消す
    //------------------------------------------------------

    Destroy();
}