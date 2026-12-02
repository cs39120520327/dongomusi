/*
制作日　2026/10/14
作成者　潘科銓
progress name  :destructible tree

*/



#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleTree.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UMaterialInterface;

UCLASS()
class ROLYPOLY2_API ADestructibleTree : public AActor
{
	GENERATED_BODY()

public:
	ADestructibleTree();

	UFUNCTION(BlueprintCallable, Category = "Tree")
	void HideLeaves();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
	TObjectPtr<UStaticMeshComponent> TreeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tree")
	TObjectPtr<UBoxComponent> TrunkCollision;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree")
	TObjectPtr<UMaterialInterface> HiddenLeafMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tree")
	int32 LeafMaterialIndex = 1;
};