#include "ItemSizeUp.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

//プレイヤーのメソッドを使うため
#include "DangoPawn.h"

AItemSizeUp::AItemSizeUp()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AItemSizeUp::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("ItemSizeUp BeginPlay: %s"), *GetName());

	// Blueprintで設定が上書きされていても接触するように再設定
	if (m_pBoxComp)
	{
		m_pBoxComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		m_pBoxComp->SetCollisionResponseToAllChannels(ECR_Overlap);
		m_pBoxComp->SetGenerateOverlapEvents(true);

		// 二重登録を避けてから登録(Super側で登録済みでも安全)
		m_pBoxComp->OnComponentBeginOverlap.RemoveDynamic(this, &AItemSizeUp::OnOverlapBegin);
		m_pBoxComp->OnComponentBeginOverlap.AddDynamic(this, &AItemSizeUp::OnOverlapBegin);
	}

	//初期の大きさを設定
	m_baseScale3D = GetActorScale() * m_baseScaleRatio;

	SetActorScale3D(m_baseScale3D);

}

void AItemSizeUp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (m_state == ITEM_STATE_NONE)
	{
		RotateItem(m_itemRotationSpeed);
	}


	// プレイヤーのスケールに合わせる
	if (APawn* pPlayer = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		SetActorScale3D(m_baseScale3D * (1.0f + Cast<ADangoPawn>(pPlayer)->GetPlayerScale() * 0.5f));
		//UE_LOG(LogTemp, Warning, TEXT("ItemSizeUp Scale: %s"), *GetActorScale().ToString());
	}
}

void AItemSizeUp::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 二重取得防止
	if (m_state != ITEM_STATE_NONE) { return; }

	// 自分自身・無効なActorは無視
	if (OtherActor == nullptr || OtherActor == this) { return; }

	// 対象判定:プレイヤーと衝突したかどうか
	const bool isTarget = (Cast<ADangoPawn>(OtherActor) != nullptr);
	if (!isTarget) { return; }

	// アイテムを消す
	m_state = ITEM_STATE_DESTROY;
	Destroy();

	//プレイヤーの大きさに反映させる
	Cast<ADangoPawn>(OtherActor)->AddPlayerScale(m_addScale);
}