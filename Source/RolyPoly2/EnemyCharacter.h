//----------------------------------------------------------
// ファイル名        ：EnemyChara.h
// 概要              ：敵キャラを制御するCharacterオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/10/09 作成
//                  ：
//----------------------------------------------------------

#pragma once

#include "GameFramework/Character.h"
#include "CoreMinimal.h"
#include "EnemyCharacter.generated.h"

class ADangoPawn;

UCLASS()
class ROLYPOLY2_API AEnemyChara : public ACharacter
{
    GENERATED_BODY()

public:

    // コンストラクタ
    AEnemyChara();

protected:

    // ゲーム開始時
    virtual void BeginPlay() override;

public:

    // 毎フレーム
    virtual void Tick(float DeltaTime) override;

    // 入力
    virtual void SetupPlayerInputComponent(
        class UInputComponent* PlayerInputComponent
    ) override;


    // 探索処理
    void UpdateSearch(float _deltaTime);

    // 追尾処理
    void UpdateChase(float _deltaTime);


    // プレイヤーとの接触判定
    UFUNCTION()
    void OnOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );


private:

    // プレイヤー
    UPROPERTY()
    ADangoPawn* m_pPlayerChara;


    // 探索範囲
    UPROPERTY(EditAnywhere, Category = "Search")
    double m_searchDistance;


    // 探索インターバル
    UPROPERTY(EditAnywhere, Category = "Search")
    float m_searchInterval;


    // 追尾速度
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseSpeed;


    // 追尾回転速度
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseRotSpeed;


    // 追尾停止範囲
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopDistance;


    // 追尾停止時間
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopTime;


    // 与えるダメージ
    UPROPERTY(EditAnywhere, Category = "Chase")
    int m_hitDamage;


    // 探索時間カウント
    float m_searchIntervalCnt;


    // 追尾停止時間カウント
    float m_chaseStopTimeCnt;


    // 探索結果
    bool m_bSearchResult;


    // 追尾停止フラグ
    bool m_bChaseStop;
};