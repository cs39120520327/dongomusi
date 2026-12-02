#include "FogWall.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

AFogWall::AFogWall()
{
	PrimaryActorTick.bCanEverTick = true;

	// 建立碰撞
	FogCollision = CreateDefaultSubobject<UBoxComponent>(
		TEXT("FogCollision")
	);

	RootComponent = FogCollision;

	FogCollision->SetCollisionEnabled(
		ECollisionEnabled::QueryAndPhysics
	);

	FogCollision->SetCollisionProfileName(TEXT("BlockAll"));

	// 建立迷霧外觀
	FogMesh = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("FogMesh")
	);

	FogMesh->SetupAttachment(RootComponent);

	// 外觀不需要額外碰撞
	FogMesh->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);
}

void AFogWall::BeginPlay()
{
	Super::BeginPlay();

	if (FogMaterial)
	{
		DynamicFogMaterial =
			UMaterialInstanceDynamic::Create(
				FogMaterial,
				this
			);

		FogMesh->SetMaterial(0, DynamicFogMaterial);

		DynamicFogMaterial->SetScalarParameterValue(
			TEXT("FogOpacity"),
			1.0f
		);
	}
}

void AFogWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsFading)
		return;

	CurrentOpacity = FMath::FInterpConstantTo(
		CurrentOpacity,
		0.0f,
		DeltaTime,
		FadeSpeed
	);

	if (DynamicFogMaterial)
	{
		DynamicFogMaterial->SetScalarParameterValue(
			TEXT("FogOpacity"),
			CurrentOpacity
		);
	}

	if (CurrentOpacity <= 0.01f)
	{
		FogCollision->SetCollisionEnabled(
			ECollisionEnabled::NoCollision
		);

		FogMesh->SetVisibility(false);

		bIsFading = false;
	}
}

void AFogWall::RemoveFog()
{
	bIsFading = true;
}