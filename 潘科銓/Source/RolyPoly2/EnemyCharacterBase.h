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
#include "EnemyCharacterBase.generated.h"

UCLASS()
class ROLYPOLY2_API AEnemyCharacterBase : public ACharacter
{
    GENERATED_BODY()

public:
    //コンストラクタ
    AEnemyCharacterBase();

protected:
    //ゲームスタート時、もしくは生成時に呼ばれる
    virtual void BeginPlay() override;

    //ゲーム終了時、もしくは消滅時に呼ばれる
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
    //毎フレームの更新処理
    virtual void Tick(float DeltaTime) override;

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
    
    //ヒットポイント
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyHP = 100.0f;

    //移動速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float EnemyMoveSpeed = 300.0f;

    //移動クールタイム
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float MoveCoolTime = 2.0f;

    //移動した後のタイマー
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float MoveCoolTimer = 0.0f;

    //ダメージを受けたかどうか
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    bool bIsDamaged = false;
    
    //ダメージクールタイム
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DamageCoolTime = 0.5f;

    //ダメージを受けた後のタイマー
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DamageTimer = 0.0f;

    //敵の消滅するまでの時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DestroyTime = 2.0f;

    //消滅するまでの計測時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float DestroyTimer = 0.0f;

    //敵のサイズ（主に強さを表すものとして使用）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float m_UseTargetScale = 0.0f;

    //敵マネージャのポインタ
    UEnemyMng* m_pEnemyMng = nullptr;


protected:

    // プレイヤーへの追跡処理
    virtual void ChasePlayer(float DeltaTime);

    // プレイヤーへの攻撃処理
    virtual void AttackPlayer();

    // ダメージ処理
    virtual void ReceiveEnemyDamage(float Damage);

    // 敵の消滅状態の更新処理
    virtual void UpdateDestroyState(float DeltaTime);

    // 死亡時に指定した敵を生成
    void SpawnEnemyOnDeath();

protected:

    // 生成する敵の種類
    UPROPERTY(EditAnywhere, Category = "Enemy Spawn")
    TSubclassOf<AEnemyCharacterBase> EnemyToSpawn;


    // 生成位置の補正
    UPROPERTY(EditAnywhere, Category = "Enemy Spawn")
    FVector SpawnOffset = FVector(0.0f, 0.0f, 0.0f);

    // 二重生成防止
    bool bHasSpawnedEnemy = false;

};
