//----------------------------------------------------------
// ファイル名        ：EnemyCharacterBase.h
// 概要              ：敵キャラの基本要素を制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成
//                   ：2026/11/24 小野寺 敵が消滅するまでの時間を設定。
//                   ：・状態定義と現在の状態を表す変数はどのEnemyでも使えうるとして、
//                      派生クラスから基本クラスに置き換えました。
//                      ・また、跳ねる動きによって衝突のしづらさがあったので、
//                      移動した後のクールダウンを実装しました。
//                   ：
//----------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "EnemyMng.h"
#include "GameFramework/Character.h"
#include "Components/BoxComponent.h"
#include "EnemyCharacterBase.generated.h"

//前方宣言
class ADangoPawn;

UCLASS()
class ROLYPOLY2_API AEnemyCharacterBase : public ACharacter
{
    GENERATED_BODY()

public:
    //コンストラクタ
    AEnemyCharacterBase();

protected:
    //ゲームスタート時、もしくは生成時に呼ばれる
    virtual void BeginPlay();

    //ゲーム終了時、もしくは消滅時に呼ばれる
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

public:
    //毎フレームの更新処理
    virtual void Tick(float DeltaTime);

protected:

    //状態定義
    enum ENEMY_STATE {
        ENEMY_STATE_NONE = 0,  //通常時
        ENEMY_STATE_CHASE,     //追尾中
        ENEMY_STATE_ATTACK,    //攻撃中
        ENEMY_STATE_DESTROY,   //消滅中
        ENEMY_STATE_UNIQUE,    //特殊行動
        ENEMY_STATE_NUM        //状態の数
    };

    //現在の状態
    ENEMY_STATE m_enemyState = ENEMY_STATE_NONE;

    // 敵の基本ステータス
    
    //最大ヒットポイント
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyMaxHP = 100.0f;

    //ヒットポイント
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyHP = EnemyMaxHP;

    //攻撃力
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyAttack = 1.0f;

    //ノックバックの強さ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float KnockbackStrength = 700.f;

    //移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyMoveSpeed = 300.0f;

    //ダメージを追うようになる相手の最低限の移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float MinDamageSpeed = 300.0f;

    //敵のサイズ（主に強さを表すものとして使用）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float m_UseTargetScale = 0.0f;

    // 探索距離
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Search")
    float m_searchDistance = 1000.0f;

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

    //ダメージ間隔
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DamageInterval = 0.5f;

    //敵の消滅するまでの時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DestroyTime = 2.0f;

    //攻撃の判定時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    float AttackDuration = 0.2f;

    //探索時間カウント
    float m_searchIntervalCnt = 0.0f;

    //移動間隔時間カウント
    float m_MoveIntervalCnt = 0.0f;

    //追尾停止時間カウント
    float m_chaseStopTimeCnt = 0.0f;

    //攻撃の経過時間
    float m_AttackTimeCnt = 0.0f;

    //ダメージを受けた後のタイマー
    float m_DamageTimeCnt = 0.0f;

    //消滅するまでの計測時間
    float m_DestroyTimeCnt = 0.0f;

protected:
    //boolean系統

    // 探索・追尾用
    bool m_bSearchResult = false;       //探索結果
    bool m_bChaseStop = false;          //追尾停止フラグ
    bool m_bOverlapped = false;         //プレイヤーとのオーバーラップフラグ

    // 攻撃用
    bool m_bAttacking = false;          //攻撃を開始したか
    bool m_bAttackHit = false;          // 攻撃を当てたか

    //ダメージ用
    bool bIsDamaged = false;            //ダメージを受けたかどうか

protected:

    // 探索処理
    virtual void SearchPlayer(float DeltaTime, FVector Direction);

    // プレイヤーへの追跡処理
    virtual void ChasePlayer(float DeltaTime, FVector Direction);

    //移動更新処理
    virtual void UpdateMoving(float DeltaTime, FVector Direction);

    // プレイヤーへの攻撃処理
    virtual void AttackPlayer(float DeltaTime, FVector Direction);

    //プレイヤーへの特殊攻撃処理
    virtual void UniqueAttackPlayer(float DeltaTime, FVector Direction);

    //ダメージを与える処理
    virtual void ApplyDamage();

    // ダメージを受ける処理
    virtual void ReceiveDamage(float Damage);

    // 敵の消滅状態の更新処理
    virtual void UpdateDestroyState(float DeltaTime);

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
