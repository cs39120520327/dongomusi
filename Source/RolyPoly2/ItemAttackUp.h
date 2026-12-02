#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "DangoPawn.h"
#include "ItemAttackUp.generated.h"   // ← 必ず最後のinclude

UCLASS()
class ROLYPOLY2_API AItemAttackUp : public AItemBase
{
	GENERATED_BODY()

public:
	AItemAttackUp();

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
	UPROPERTY(EditAnywhere, Category = "AttackUp")
	float m_addAttack = 1.f;

	// 判定対象のタグ(プレイヤーに付いているタグ)
	UPROPERTY(EditAnywhere, Category = "AttackUp")
	FName m_targetTag = TEXT("DangoPawn");

	// タグ判定を使うか(オフなら Pawn なら何でも対象)
	UPROPERTY(EditAnywhere, Category = "AttackUp")
	bool m_useTagCheck = false;

	// プレイヤーのスケールに対する倍率(1.0 = 同じ大きさ)
	UPROPERTY(EditAnywhere, Category = "AttackUp")
	float m_baseScaleRatio = 0.6f;

	// プレイヤーのスケールに対する倍率(1.0 = 同じ大きさ)
	UPROPERTY(EditAnywhere, Category = "AttackUp")
	FVector m_baseScale3D;

};