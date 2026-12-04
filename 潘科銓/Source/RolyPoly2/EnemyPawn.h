//----------------------------------------------------------
// ファイル名        ：EnemyChara.h
// 概要              ：敵キャラを制御するPawnオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/10/09 作成
//                   ：
//----------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnemyPawn.generated.h"

class ADangoPawn;
class UBoxComponent;

UCLASS()
class ROLYPOLY2_API AEnemyPawn : public APawn
{
    GENERATED_BODY()

public:
    // コンストラクタ
    AEnemyPawn();

protected:
    // ゲーム開始時、または生成時に呼ばれる処理
    virtual void BeginPlay() override;

public:
    // 毎フレームの更新処理
    virtual void Tick(float DeltaTime) override;

    // 各入力関係メソッドとのバインド処理
    virtual void SetupPlayerInputComponent
    (class UInputComponent* PlayerInputComponent) override;

public:

    // 探索処理
    void UpdateSearch(float _deltatime);

    // 追尾処理
    void UpdateChase(float _deltatime);

    // プレイヤーとの接触判定
    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

private:
    UPROPERTY()
    ADangoPawn* m_pPlayerChara; //プレイヤー

    UPROPERTY(EditAnywhere, Category = "Search")
    double m_searchDistance;    //探索範囲


    UPROPERTY(EditAnywhere, Category = "Search")
    float m_searchInterval;     //探索インターバル

    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseSpeed;         //追尾速度

    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseRotSpeed;      //追尾回転速度

    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopDistance;  //追尾停止範囲

    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopTime;      //追尾停止時間

    UPROPERTY(EditAnywhere, Category = "Chase")
    int m_hitDamage;            //与えるダメージ量

    UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Collision",
        meta = (AllowPrivateAccess = "true"))
    UBoxComponent* CollisionComponent;  //当たり判定作成
    
    float m_searchIntervalCnt;  //探索時間カウント
    float m_chaseStopTimeCnt;   //追尾停止時間カウント

    bool m_bSearchResult;       //探索結果
    bool m_bChaseStop;          //追尾停止フラグ

    bool m_bOverlapped;         //プレイヤーとのオーバーラップフラグ
};