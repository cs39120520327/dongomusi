//----------------------------------------------------------
// ファイル名        ：EnemySpider.h
// 概要              ：敵キャラのクモ（糸を吐き、速度を妨害）
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/09 作成　
//                   ：
//----------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacterBase.h"
#include "EnemySpider.generated.h"


//前方宣言
class AEnemySpiderThread;


UCLASS()
class ROLYPOLY2_API AEnemySpider : public AEnemyCharacterBase
{
	GENERATED_BODY()
	
public:

    //コンストラクタ
    AEnemySpider();

protected:

    // ゲーム開始時、または生成時に呼ばれる処理
    void BeginPlay() override;

    //ゲーム終了時、もしくは消滅時に呼ばれる
    void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:

    // 毎フレームの更新処理
    virtual void Tick(float DeltaTime) override;

    // 移動更新処理
    virtual void UpdateMoving(float DeltaTime, FVector Direction) override;

    // 攻撃処理
    void AttackPlayer(float DeltaTime, FVector Direction) override;

    //特殊攻撃処理
    void UniqueAttackPlayer(float DeltaTime, FVector Direction) override;

    // 糸を生成する処理
    void SpawnThread();

protected:

    // 攻撃ジャンプの前方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpHorizontalAttackSpeed = 300.0f;

    // 攻撃ジャンプの上方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpVerticalAttackSpeed = 200.0f;

    // 糸の弾のクラス
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spider|Thread")
    TSubclassOf<AEnemySpiderThread> ThreadClass;


private:

    //空中にいるかどうか
    UPROPERTY()
    bool m_bAttackJumpWasAirborne = false;

    //糸吐きカウント
    float m_bSpiderThreadCnt = 0.0f;

    //糸吐き感覚
    float m_bSpiderThreadInterval = 5.0f;

};
