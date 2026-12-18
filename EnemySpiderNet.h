//----------------------------------------------------------
// ファイル名        ：EnemySpiderNet.h
// 概要              ：プレイヤーが近づくと鈍足にするActorオブジェクト
// 作成者            ：25CU0315 﨑邊陽太
// 更新内容          ：2026/12/11 作成
//                   ：
//----------------------------------------------------------


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnemySpiderNet.generated.h"

class ADangoPawn;

UCLASS()
class ROLYPOLY2_API AEnemySpiderNet : public AActor
{
    GENERATED_BODY()

public:
    // コンストラクタ
    AEnemySpiderNet();

protected:
    // ゲームスタート時、もしくは生成時に呼ばれる
    virtual void BeginPlay() override;

    // ゲーム終了時、もしくは消滅時に呼ばれる
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
    //毎フレームの更新処理
    virtual void Tick(float DeltaTime) override;

protected:

    // 蜘蛛の巣のメッシュ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Net")
    UStaticMeshComponent* NetMesh;

    // 蜘蛛の巣の鈍足範囲コリジョン
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Net")
    USphereComponent* SlowArea;

    // 蜘蛛の巣の鈍足範囲の半径
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Net")
    float SlowAreaRadius = 1000.0f;

    // プレイヤーが範囲に入ったとき
    UFUNCTION()
    void OnSlowAreaBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

    // プレイヤーが範囲から出たとき
    UFUNCTION()
    void OnSlowAreaEndOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex
    );

    // 巣の滞在時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Net")
    float NetLifeTime = 15.0f;

    // 滞在時間のカウント
    float NetLifeTimeCnt = 0.0f;

private:
    // この巣に入っているプレイヤー
    TSet<TWeakObjectPtr<ADangoPawn>> SlowedPlayers;

};
