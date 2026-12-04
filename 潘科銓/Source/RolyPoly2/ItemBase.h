//----------------------------------------------------------
// ファイル名		：ItemBase.h
// 概要				：アイテムのベースクラス
// 作成者			：25CU0327 潘科銓
// 更新内容			：2026/06/19 作成
//					：202 を追加、を修正
//----------------------------------------------------------

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemBase.generated.h"

//前方宣言
class UBoxComponent;
class UStaticMeshComponent;
class ADangoPawn;


UCLASS()
class ROLYPOLY2_API AItemBase : public AActor
{
	GENERATED_BODY()

protected:
	//アイテムのステート
	enum ITEM_STATE
	{
		ITEM_STATE_NONE = 0,//何も起こっていない
		ITEM_STATE_COLLIDED,//接触時
		ITEM_STATE_DESTROY,//消滅
		ITEM_STATE_NUM//ステートの数
	};

public:
	// コンストラクタ
	AItemBase();

protected:
	// ゲームスタート時、または生成時に呼ばれる処理
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	//オーバーラップ接触し始めた時に呼ばれるイベント関数を登録
	UFUNCTION()
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
protected:
	//アイテムを回転
	virtual void RotateItem(float _rotateSpeed);
	//エディタ側で編集できるメンバ変数
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* m_pBoxComp;//アイテム接触用コリジョン
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* m_pItemMesh;//アイテムメッシュ
protected:
	UPROPERTY()
	USceneComponent* m_pBase;//ベースコンポーネント

	UPROPERTY(EditAnywhere)
	float m_itemRotationSpeed;//回転速度

	UPROPERTY(EditAnywhere)
	float m_itemRiseSpeed;;//取得時の上昇速度

	UPROPERTY(EditAnywhere)
	float m_collidedStateTime;//接触演出設定時間

	//生成して何秒たったかをカウントするタイマー
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	float m_SpawnTimer;

	//生成して何秒たったらコライダーをオンにするかを設定
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	float m_CanOverlapTime;

	//派生クラスで使えるようにprotectedに設定する変数
protected:
	float m_collidedTimeCnt;//接触演出カウント
	ITEM_STATE m_state;//ステート管理
};


