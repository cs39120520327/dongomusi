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
#include "Components/BoxComponent.h"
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
    virtual void BeginPlay() override;

public:
    
    // 毎フレームの更新処理
    virtual void Tick(float DeltaTime) override;

    // 探索処理
    void UpdateSearch(float DeltaTime);

    // 追尾処理
    void UpdateChase(float DeltaTime, FVector Direction);

    // ジャンプ処理
    void JumpEnemy(float DeltaTime, FVector Direction);

    // 攻撃ジャンプ処理
    void JumpAttackEnemy(float DeltaTime, FVector Direction);

    // 攻撃処理
    virtual void AttackPlayer() override;

    //プレイヤーとの接触判定
    UFUNCTION()
    void OnHit(
        UPrimitiveComponent* HitComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        FVector NormalImpulse,
        const FHitResult& Hit);

    //攻撃範囲との接触判定
    UFUNCTION()
    void OnAttackOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

    // 着地時の攻撃判定
    UFUNCTION()
    void OnLandingAttackOverlap(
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

    //メッシュ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Mesh, meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* m_pMesh;

    // 攻撃判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Collision",
        meta = (AllowPrivateAccess = "true"))
    UBoxComponent* AttackCollision;


    // 探索距離
    UPROPERTY(EditAnywhere, Category = "Search")
    float m_searchDistance = 1000.0f;

    // 探索間隔
    UPROPERTY(EditAnywhere, Category = "Search")
    float m_searchInterval = 2.0f;

    // ジャンプの前方向速度
    UPROPERTY(EditAnywhere, Category = "Jump")
    float JumpHorizontalSpeed = 400.0f;

    // ジャンプの上方向速度
    UPROPERTY(EditAnywhere, Category = "Jump")
    float JumpVerticalSpeed = 400.0f;

    // 攻撃ジャンプの前方向速度
    UPROPERTY(EditAnywhere, Category = "Jump")
    float JumpHorizontalAttackSpeed = 300.0f;

    // 攻撃ジャンプの上方向速度
    UPROPERTY(EditAnywhere, Category = "Jump")
    float JumpVerticalAttackSpeed = 800.0f;

    // ジャンプ間隔
    UPROPERTY(EditAnywhere, Category = "Jump")
    float JumpInterval = 2.0f;

    // 回転速度
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseRotSpeed = 5.0f;

    // 追尾停止距離
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopDistance = 80.0f;

    // 追尾停止時間
    UPROPERTY(EditAnywhere, Category = "Chase")
    float m_chaseStopTime = 3.0f;


    // 着地時の攻撃判定
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Collision",
        meta = (AllowPrivateAccess = "true"))
    UBoxComponent* LandingAttackCollision;

    // 着地攻撃の判定時間
    UPROPERTY(EditAnywhere, Category = "Attack")
    float LandingAttackDuration = 0.2f;

    // 探索時間カウント
    float m_searchIntervalCnt = 0.0f;

    // ジャンプ時間カウント
    float m_jumpIntervalCnt = 0.0f;

    // 追尾停止時間カウント
    float m_chaseStopTimeCnt = 0.0f;


    // 着地攻撃の経過時間
    float m_landingAttackTimeCnt = 0.0f;

    // 探索・追尾用
    bool m_bSearchResult = false;       //探索結果
    bool m_bChaseStop = false;          //追尾停止フラグ
    bool m_bOverlapped = false;         //プレイヤーとのオーバーラップフラグ

    // 攻撃ジャンプ用
    bool m_bAttackJumpStarted = false;       //攻撃ジャンプを開始したか
    bool m_bAttackJumpWasAirborne = false;   //一度でも空中にいたか
    
    bool m_bLandingAttackActive = false;     // 着地攻撃中か
    bool m_bLandingAttackHit = false;        // 攻撃を当てたか

    // 移動しない敵かどうか
    UPROPERTY(EditAnywhere, Category = "Enemy")
    bool m_bStillEnemy = false;
};
