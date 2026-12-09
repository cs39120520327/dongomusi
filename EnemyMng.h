
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EnemyMng.generated.h"

class AEnemyCharacterBase;

UCLASS()
class ROLYPOLY2_API UEnemyMng : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UEnemyMng();

    // 敵を登録する
    void RegisterEnemy(AEnemyCharacterBase* Enemy);

    // 敵を登録解除する
    void UnregisterEnemy(AEnemyCharacterBase* Enemy);

    //敵が倒されたときに処理する
    void OnEnemyKilled();

    // 現在の敵数を取得する
    int32 GetEnemyCount() const;

    //プレイヤーの敵の倒した数を取得する
    int32 GetEnemyKillCount() const;

    //ボスが出現したかどうか確認
    bool GetBossSpawned() const;

    // 敵リストを取得する
    const TArray<TObjectPtr<AEnemyCharacterBase>>& GetEnemyList() const;

    // 敵を生成する
    AEnemyCharacterBase* SpawnEnemy(
        TSubclassOf<AEnemyCharacterBase> EnemyClass,
        const FVector& SpawnLocation,
        const FRotator& SpawnRotation
    );

protected:

    // World開始時
    virtual void OnWorldBeginPlay(UWorld& InWorld) override;

    // 初期敵生成
    void SpawnInitialEnemies();

    //ボスを生成
    void SpawnBoss();

private:

    // 敵リスト
    UPROPERTY()
    TArray<TObjectPtr<AEnemyCharacterBase>> EnemyList;

    //プレイヤーが敵を倒した数
    int32 m_EnemyKillCount = 0;

    //ボスが出現したかどうか
    bool m_bBossSpawned = false;

    // ボスのクラス
    UPROPERTY(EditAnywhere, Category = "Boss")
    TSubclassOf<AEnemyCharacterBase> m_BossClass;

    // ボスの生成位置
    UPROPERTY(EditAnywhere, Category = "Boss")
    FVector m_BossSpawnLocation = FVector(0.0f, 0.0f, 100.0f);



};
