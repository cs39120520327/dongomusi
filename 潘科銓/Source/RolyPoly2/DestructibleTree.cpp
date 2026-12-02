#include "DestructibleTree.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

ADestructibleTree::ADestructibleTree()
{
	PrimaryActorTick.bCanEverTick = false;

	TreeMesh = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("TreeMesh"));

	SetRootComponent(TreeMesh);

	// 木模型は当たり判定しない
	TreeMesh->SetCollisionEnabled(
		ECollisionEnabled::NoCollision);

	TrunkCollision = CreateDefaultSubobject<UBoxComponent>(
		TEXT("TrunkCollision"));

	TrunkCollision->SetupAttachment(RootComponent);

	// 樹幹hitbox
	TrunkCollision->SetBoxExtent(
		FVector(25.0f, 25.0f, 100.0f));

	TrunkCollision->SetCollisionEnabled(
		ECollisionEnabled::QueryAndPhysics);

	TrunkCollision->SetCollisionProfileName(
		TEXT("BlockAll"));
}

void ADestructibleTree::HideLeaves()
{
	if (TreeMesh && HiddenLeafMaterial)
	{
		TreeMesh->SetMaterial(
			LeafMaterialIndex,
			HiddenLeafMaterial);
	}
}