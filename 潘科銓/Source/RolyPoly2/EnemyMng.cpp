
#include "EnemyMng.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyCharacterBase.h"
#include "EnemyCharacterJump.h"
#include "EnemyCharacterJumpBOSS.h"
#include "Engine/World.h"


UEnemyMng::UEnemyMng()
{
    static ConstructorHelpers::FClassFinder<AEnemyCharacterBase>
        BossBP(TEXT("/Game/Enemy/BP_EnemyCharacterJumpBOSS"));

    if (BossBP.Succeeded())
    {
        m_BossClass = BossBP.Class;
    }

}

// 敵を登録する
void UEnemyMng::RegisterEnemy(AEnemyCharacterBase* Enemy)
{
    if (!IsValid(Enemy)) { return; }

    // 重複登録を防ぐ
    EnemyList.AddUnique(Enemy);

    //入力の表示
    GEngine->AddOnScreenDebugMessage(
        -1,
        5.0f,
        FColor::Green,
        FString::Printf(TEXT("敵総数: %i"), GetEnemyCount())
    );

}

// 敵を登録解除する
void UEnemyMng::UnregisterEnemy(AEnemyCharacterBase* Enemy)
{
    if (!Enemy) { return; }

    EnemyList.Remove(Enemy);

    //入力の表示
    GEngine->AddOnScreenDebugMessage(
        -1,
        5.0f,
        FColor::Green,
        FString::Printf(TEXT("敵総数: %i"), GetEnemyCount())
    );

}

//敵が倒されたときに処理する
void UEnemyMng::OnEnemyKilled()
{
    //敵の倒した数を加算
    m_EnemyKillCount++;

    //もし敵が5体以上倒された場合、ボスをスポーンさせる
    if (m_EnemyKillCount >= 3 && !m_bBossSpawned)
    {
        //SpawnBoss();
    }
}

// 現在の敵数を取得する
int32 UEnemyMng::GetEnemyCount() const
{
    return EnemyList.Num();
}

//プレイヤーの敵の倒した数を取得する
int32 UEnemyMng::GetEnemyKillCount() const
{
    return m_EnemyKillCount;
}

//ボスが出現したかどうか確認
bool UEnemyMng::GetBossSpawned() const
{
    return false;
}

// 敵リストを取得する
const TArray<TObjectPtr<AEnemyCharacterBase>>&
UEnemyMng::GetEnemyList() const
{
    return EnemyList;
}

// 敵を生成する
AEnemyCharacterBase* UEnemyMng::SpawnEnemy(
    TSubclassOf<AEnemyCharacterBase> EnemyClass,
    const FVector& SpawnLocation,
    const FRotator& SpawnRotation)
{
    UWorld* World = GetWorld();

    if (!World || !EnemyClass) { return nullptr; }

    // 敵を生成
    FActorSpawnParameters SpawnParams;

    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AEnemyCharacterBase* SpawnedEnemy =
        World->SpawnActor<AEnemyCharacterBase>(
            EnemyClass,
            SpawnLocation,
            SpawnRotation,
            SpawnParams
        );

    if (SpawnedEnemy)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            10.0f,
            FColor::Yellow,
            FString::Printf(
                TEXT("Spawned: %s | Location: %s"),
                *SpawnedEnemy->GetName(),
                *SpawnedEnemy->GetActorLocation().ToString()
            )
        );

        UE_LOG(LogTemp, Warning, TEXT("Name: %s"),
            *SpawnedEnemy->GetName());

        UE_LOG(LogTemp, Warning, TEXT("Location: %s"),
            *SpawnedEnemy->GetActorLocation().ToString());

        UE_LOG(LogTemp, Warning, TEXT("Hidden: %d"),
            SpawnedEnemy->IsHidden());

        // コンポーネントの状態を確認
        UE_LOG(LogTemp, Warning, TEXT("RootComponent: %s"),
            *GetNameSafe(SpawnedEnemy->GetRootComponent()));
    }

    // BeginPlayで登録されるため、ここでは登録しない
    return SpawnedEnemy;
}

// World開始時
void UEnemyMng::OnWorldBeginPlay(UWorld& InWorld) {

}

// 初期敵生成
void UEnemyMng::SpawnInitialEnemies() {

}

//ボスを生成
void UEnemyMng::SpawnBoss()
{
    //ボスがすでに生成されてないか確認
    if (m_bBossSpawned) { return; }

    APawn* Player = nullptr;
    Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    //入力の表示
    GEngine->AddOnScreenDebugMessage(
        -1,
        5.0f,
        FColor::Green,
        FString::Printf(TEXT("Player:%s"), Player ? TEXT("true") : TEXT("false"))
    );

    if (Player)
    {
        // プレイヤーの位置を取得
        FVector PlayerLocation = Player->GetActorLocation();

        // プレイヤーの前方300移動した位置
        FVector SpawnLocation = PlayerLocation;
        SpawnLocation.Z += 200.0f;
            
        //ボスのクラスを指定し、ボス敵を生成
        SpawnEnemy(m_BossClass, SpawnLocation, FRotator::ZeroRotator);
    }

    //ボスがスポーンしたことを保存
    m_bBossSpawned = true;

    
}

