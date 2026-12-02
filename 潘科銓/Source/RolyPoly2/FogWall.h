#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FogWall.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;

UCLASS()
class ROLYPOLY2_API AFogWall : public AActor
{
	GENERATED_BODY()

public:

	AFogWall();

protected:

	virtual void BeginPlay() override;

public:

	virtual void Tick(float DeltaTime) override;

	// 迷霧碰撞
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UBoxComponent* FogCollision;

	// 迷霧外觀
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* FogMesh;

	// 迷霧材質
	UPROPERTY(EditAnywhere, Category = "Fog")
	UMaterialInterface* FogMaterial;

	// 消散速度
	UPROPERTY(EditAnywhere, Category = "Fog")
	float FadeSpeed = 1.5f;

	// 消散函式
	UFUNCTION(BlueprintCallable, Category = "Fog")
	void RemoveFog();

private:

	UMaterialInstanceDynamic* DynamicFogMaterial;

	float CurrentOpacity = 1.0f;

	bool bIsFading = false;
};