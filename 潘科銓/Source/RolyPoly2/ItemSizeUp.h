#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "ItemSizeUp.generated.h"   // ← 必ず最後のinclude


UCLASS()
class ROLYPOLY2_API AItemSizeUp : public AItemBase
{
	GENERATED_BODY()

public:
	AItemSizeUp();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

protected:
	// 接触時の処理(基本クラスをオーバーライド)
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

protected:
	// 攻撃力の加算量(エディタで調整可能)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	float m_addScale = 1.f;

	// 拡大倍率(エディタで調整可能)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	float m_scaleRate = 1.2f;

	// 判定対象のタグ(プレイヤーに付いているタグ)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	FName m_targetTag = TEXT("DangoPawn");

	// タグ判定を使うか(オフなら Pawn なら何でも対象)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	bool m_useTagCheck = false;

	// プレイヤーのスケールに対する倍率(1.0 = 同じ大きさ)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	float m_baseScaleRatio = 0.3f;

	// プレイヤーのスケールに対する倍率(1.0 = 同じ大きさ)
	UPROPERTY(EditAnywhere, Category = "SizeUp")
	FVector m_baseScale3D = FVector::ZeroVector;

};