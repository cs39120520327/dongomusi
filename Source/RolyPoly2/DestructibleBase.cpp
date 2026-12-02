//----------------------------------------------------------
//ファイル名：DestructibleBase.cpp
//概　　　要：破壊可能オブジェクトを管理するActorオブジェクト
// 基本的には衝撃の強さをそれぞれ設定できるような変数を作ることが目的
//制　作　者：25CU0108 小野寺玲
//作　成　日：2026/11/20
// 更新概要 ：11/20-破壊したときの衝撃の強さをそれぞれ設定できるように設定
//11/27 潘科銓
// 石から出現させる敵
//----------------------------------------------------------
#include "Engine/World.h"
#include "DestructibleBase.h"
#include "GeometryCollection/GeometryCollectionComponent.h"

//コンストラクタ
ADestructibleBase::ADestructibleBase()
	: m_pGeometryCollection(NULL)
	, m_bIsDestroyed(false)
	, m_ImpactStrength(1.f)
	, m_ImpactDirection(FVector::ZeroVector)
	, m_ItemLocation(FVector::ZeroVector)
{
 	//更新処理を毎フレーム呼ぶかどうか
	PrimaryActorTick.bCanEverTick = false;

	//ジオメトリコレクションの作成
	m_pGeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("m_pGeometryCollection"));

	if (m_pGeometryCollection)
	{
		//ジオメトリコレクションをルートコンポーネントに指定
		SetRootComponent(m_pGeometryCollection);

		// 物理衝突イベントを有効化
		m_pGeometryCollection->SetNotifyRigidBodyCollision(true);
	}

}

//ゲームスタート時、または生成時に呼ばれる
void ADestructibleBase::BeginPlay()
{
	Super::BeginPlay();

	//スポーンした位置からアイテムのスポーン位置を記録
	m_ItemLocation = GetActorLocation();
	//高さのみ地面から少し高い位置に固定
	m_ItemLocation.Z = 10.0f;

	//canreboundタグを追加
	Tags.AddUnique("canrebound");
	
}

//毎フレーム呼ばれる更新処理
void ADestructibleBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//敵をスポーンする
void ADestructibleBase::SpawnEnemy()
{
	if (!SpawnEnemyClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnEnemyClass is not set"));
		return;
	}

	UWorld* pWorld = GetWorld();
	if (!pWorld) { return; }

	// m_ItemLocation は Z=10 で地面に埋まるため、少し高く出す
	const FVector spawnLoc = m_ItemLocation + FVector(0.f, 0.f, 100.f);

	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* pSpawned = pWorld->SpawnActor<AActor>(
		SpawnEnemyClass, spawnLoc, FRotator::ZeroRotator, params);

	UE_LOG(LogTemp, Warning, TEXT("SpawnEnemy: %s"),
		pSpawned ? TEXT("success") : TEXT("failed"));
}