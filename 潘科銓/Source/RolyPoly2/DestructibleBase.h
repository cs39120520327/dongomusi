//----------------------------------------------------------
//ファイル名：DestructibleBase.h
//概　　　要：破壊可能オブジェクトを管理するActorオブジェクト
// 基本的には衝撃の強さをそれぞれ設定できるような変数を作ることが目的
//制　作　者：25CU0108 小野寺玲
//作　成　日：2026/11/20
// 更新概要 ：11/20-破壊したときの衝撃の強さをそれぞれ設定できるように設定
//
//----------------------------------------------------------


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleBase.generated.h"

//前方宣言
class UGeometryCollectionComponent;

UCLASS()
class ROLYPOLY2_API ADestructibleBase : public AActor
{
	GENERATED_BODY()
	
public:	
	//コンストラクタ
	ADestructibleBase();

protected:
	//ゲームスタート時、または生成時に呼ばれる
	virtual void BeginPlay() override;

public:	
	//毎フレーム呼ばれる更新処理
	virtual void Tick(float DeltaTime) override;


protected:
	//ジオメトリコレクションコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Destruction")
	TObjectPtr<UGeometryCollectionComponent> m_pGeometryCollection;

	// 破壊されたかどうか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
	bool m_bIsDestroyed;

	// 破壊されたときの衝撃の強さ(倍率)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Destruction")
	float m_ImpactStrength;

	// 破壊されたときの衝撃の方向
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Destruction")
	FVector m_ImpactDirection;

	//アイテムのスポーン位置
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Destruction")
	FVector m_ItemLocation;

	//出現させるアイテムの種類(Name)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Destruction")
	FName m_ItemName;

protected:
	//ぶつかった相手が破壊する条件を達成しているか確認
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	bool canDestroyed(AActor* OtherActor);

	//SizeUpアイテムをスポーン
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void ItemSpawn(FName ItemName);

	//SizeUpアイテムをスポーン
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SpawnSizeUp();

	//AttackUpアイテムをスポーン
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SpawnAttackUp();

	// 出現させる敵のクラス(BP_EnemyCharacterJump のアセットを指定)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Destruction")
	TSubclassOf<AActor> SpawnEnemyClass;

	// 敵をスポーン(BPの「壊れた時」から呼ぶ)
	UFUNCTION(BlueprintCallable, Category = "Destruction")
	void SpawnEnemy();
};
