//----------------------------------------------------------
// ファイル名        ：EnemySpiderThread.h
// 概要              ：敵キャラ（クモ）が吐き出す糸のCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/11 作成
//                   ：
//----------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "EnemyMng.h"
#include "GameFramework/Character.h"
#include "Components/BoxComponent.h"
#include "EnemySpiderThread.generated.h"

//前方宣言
class ADangoPawn;
class AEnemySpiderNet;

UCLASS()
class ROLYPOLY2_API AEnemySpiderThread : public ACharacter
{
    GENERATED_BODY()

public:
    //コンストラクタ
    AEnemySpiderThread();

protected:
    //ゲームスタート時、もしくは生成時に呼ばれる
    virtual void BeginPlay();

    //ゲーム終了時、もしくは消滅時に呼ばれる
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

public:
    //毎フレームの更新処理
    virtual void Tick(float DeltaTime);

    // 糸の発射方向を設定
    void SetMoveDirection(FVector Direction);

    // 巣を生成する処理
    void SpawnNet();

protected:

    // 敵の基本ステータス

    //移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyMoveSpeed = 500.0f;

    // 探索距離
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search")
    float m_searchDistance = 10000.0f;

    // 回転速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chase")
    float m_chaseRotSpeed = 5.0f;

    // 追尾停止距離
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chase")
    float m_chaseStopDistance = 80.0f;


protected:
    //タイマー系統

    // 探索間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search")
    float m_searchInterval = 2.0f;

    // 追尾停止時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chase")
    float m_chaseStopTime = 3.0f;

    //移動の間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float MoveInterval = 2.0f;

    //探索時間カウント
    float m_searchIntervalCnt = 0.0f;

    //移動間隔時間カウント
    float m_MoveIntervalCnt = 0.0f;

    //追尾停止時間カウント
    float m_chaseStopTimeCnt = 0.0f;

    // 糸の生存時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thread")
    float ThreadLifeTime = 3.0f;

    // 生存時間のカウント
    float ThreadLifeTimeCnt = 0.0f;

protected:
    //boolean系統

    // 探索・追尾用
    bool m_bSearchResult = false;       //探索結果
    bool m_bChaseStop = false;          //追尾停止フラグ
    bool m_bOverlapped = false;         //プレイヤーとのオーバーラップフラグ

protected:

    // 探索処理
    virtual void SearchPlayer(float DeltaTime, FVector Direction);

    // プレイヤーへの追跡処理
    virtual void ChasePlayer(float DeltaTime, FVector Direction);

    //移動更新処理
    virtual void UpdateMoving(float DeltaTime, FVector Direction);

    //// 死亡時に指定した敵を生成
    //void SpawnEnemyOnDeath();

protected:
    //プレイヤーとの接触判定
    UFUNCTION()
    virtual void OnHit(
        UPrimitiveComponent* HitComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        FVector NormalImpulse,
        const FHitResult& Hit);

    //攻撃範囲との接触判定
    UFUNCTION()
    virtual void OnAttackRangeOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

    //攻撃の当たり判定
    UFUNCTION()
    virtual void OnAttackHitOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );


protected:
    //ポインタ

    //敵マネージャのポインタ
    UPROPERTY()
    UEnemyMng* m_pEnemyMng = nullptr;

    // プレイヤー
    UPROPERTY()
    ADangoPawn* m_pPlayerChara;

    //メッシュ
    UPROPERTY(VisibleAnywhere,
        BlueprintReadOnly,
        Category = Mesh,
        meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* m_pMesh;

    // 攻撃範囲の判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Collision",
        meta = (AllowPrivateAccess = "true"))
    UBoxComponent* AttackRangeCollision;


    //攻撃の当たり判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Collision",
        meta = (AllowPrivateAccess = "true"))
    UBoxComponent* AttackHitCollision;


    // 糸の発射方向
    FVector MoveDirection = FVector::ZeroVector;

    // 蜘蛛の巣のクラス
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Thread")
    TSubclassOf<AEnemySpiderNet> NetClass;

protected:
    //敵の生成に関する処理


    //// 生成する敵の種類

    //UPROPERTY(EditAnywhere, Category = "Enemy Spawn")

    //TSubclassOf<AEnemyCharacterBase> EnemyToSpawn;



    //// 生成位置の補正
    //UPROPERTY(EditAnywhere, Category = "Enemy Spawn")
    //FVector SpawnOffset = FVector(0.0f, 0.0f, 0.0f);

    //// 二重生成防止
    //bool bHasSpawnedEnemy = false;

};

