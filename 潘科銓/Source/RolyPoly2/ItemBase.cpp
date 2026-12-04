//----------------------------------------------------------
// ファイル名		：ItemBase.cpp
// 概要				：アイテムのベースクラス
// 作成者			：25CU0327 潘科銓
// 更新内容			：2026/06/19 作成
//					：202 を追加、を修正
//----------------------------------------------------------


#include "ItemBase.h"
#include "DangoPawn.h"
#include "GameUtility.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AItemBase::AItemBase() :
	m_itemRotationSpeed(1.0f),
	m_itemRiseSpeed(3.0f),
	m_collidedStateTime(1.0f),
	m_collidedTimeCnt(0.0f),
	m_state(ITEM_STATE_NONE),
	m_SpawnTimer(0.0f),
	m_CanOverlapTime(0.5f)
{
	//毎フレーム、このクラスのtick()を呼ぶかを決めるフラグ。必要に応じて、パフォーマンス向上のために切ることもできる
	PrimaryActorTick.bCanEverTick = true;

	//ルートに置くベースオブジェクト生成
	m_pBase = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComp"));
	RootComponent = m_pBase;

	// コリジョン判定用ボックスコンポーネント生成
	m_pBoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComp"));

	if (m_pBoxComp)
	{
		m_pBoxComp->SetupAttachment(RootComponent);

		m_pBoxComp->SetBoxExtent(FVector(50.f, 50.f, 50.f));
		m_pBoxComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		m_pBoxComp->SetCollisionObjectType(ECC_WorldDynamic);
		m_pBoxComp->SetCollisionResponseToAllChannels(ECR_Overlap);
		m_pBoxComp->SetGenerateOverlapEvents(true);
	}

	//メッシュコンポーネント（StaticMesh）生成
	m_pItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	m_pItemMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AItemBase::BeginPlay()
{
	Super::BeginPlay();

	//オーバーラップ接触し始めた時に呼ばれるイベント関数を登録
	if (m_pBoxComp) {
		m_pBoxComp->OnComponentBeginOverlap.AddDynamic(this, &AItemBase::OnOverlapBegin);
	}
}

// Called every frame
void AItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//アイテムを回転
void AItemBase::RotateItem(float _rotateSpeed) {
	// アイテムのメッシュが有効かつ回転速度が設定されている場合
	if (m_pItemMesh && _rotateSpeed > 0.f)
	{
		// 現在のFPSを測定 (_deltaTimeはオブジェクト自身が属するワールドから取得)
		float rotateCorrection = CGameUtility::GetFpsCorrection(GetWorld()->DeltaTimeSeconds);

		// アイテムのメッシュを回転させる (Z軸)
		FRotator newRot = m_pItemMesh->GetRelativeRotation() + FRotator(0, _rotateSpeed * rotateCorrection, 0);
		m_pItemMesh->SetRelativeRotation(newRot);
	}
}
void AItemBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	//Overlapした際に実行したいイベント

	//派生クラスでなにもかかれれいなければ、基本クラスに書いたこちらの関数が呼ばれる
}


