//----------------------------------------------------------
// ファイル名        ：EnemyCharacterJump.h
// 概要              ：敵キャラの一種（飛び跳ねながらプレイヤーに向かってくる）
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/11/13 作成　
//                   ：2026/11/23 小野寺　プレイヤーとの接触による被ダメージ判定を
//                      カプセルコンポーネントが行えるように変更          
//                   ：
//----------------------------------------------------------


#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacterBase.h"
#include "EnemyCharacterJump.generated.h"

class ADangoPawn;

UCLASS()
class ROLYPOLY2_API AEnemyCharacterJump : public AEnemyCharacterBase
{
    GENERATED_BODY()

public:

    //コンストラクタ
    AEnemyCharacterJump();

protected:

    // ゲーム開始時、または生成時に呼ばれる処理
    void BeginPlay() override;

    //ゲーム終了時、もしくは消滅時に呼ばれる
    void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
    
    // 毎フレームの更新処理
    void Tick(float DeltaTime);

    //移動更新処理
    virtual void UpdateMoving(float DeltaTime, FVector Direction) override;

    // 攻撃処理
    void AttackPlayer(float DeltaTime, FVector Direction) override;

    //特殊攻撃処理
    void UniqueAttackPlayer(float DeltaTime, FVector Direction) override;

    //ジャンプ処理
    void JumpEnemy(float DeltaTime, FVector Direction);

    //攻撃ジャンプ処理
    void JumpAttackEnemy(float DeltaTime, FVector Direction);

    //とびかかりジャンプ処理
    void JumpPounceEnemy(float DeltaTime, FVector Direction);

protected:
    // ジャンプの前方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpHorizontalSpeed = 300.0f;

    // ジャンプの上方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpVerticalSpeed = 300.0f;

    // 攻撃ジャンプの前方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpHorizontalAttackSpeed = 100.0f;

    // 攻撃ジャンプの上方向速度
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jump")
    float JumpVerticalAttackSpeed = 700.0f;

private:

    //空中にいるかどうか
    UPROPERTY()
    bool m_bAttackJumpWasAirborne = false;




};
