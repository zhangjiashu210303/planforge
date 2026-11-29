// Copyright Epic Games, Inc. All Rights Reserved.
// PlanForge 合并版：楼梯改为静态网格体实例（每级一个 Cube），不使用 ProceduralMeshComponent。

#include "WallBuilderStairActor.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"

namespace
{
	UStaticMesh* GetCubeMesh()
	{
		return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
}

AWallBuilderStairActor::AWallBuilderStairActor()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	CollisionBox->SetBoxExtent(FVector(50.0f));
	CollisionBox->SetVisibility(false);

	StairMesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("StairMesh"));
	StairMesh->SetupAttachment(CollisionBox);
	if (UStaticMesh* Cube = GetCubeMesh()) StairMesh->SetStaticMesh(Cube);
	StairMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	StairMesh->SetCollisionResponseToAllChannels(ECR_Block);
	StairMesh->SetCollisionObjectType(ECC_WorldStatic);
}

void AWallBuilderStairActor::SetStairParameters(const FStairParameters& InParams)
{
	StairParams = InParams;
	RebuildMesh();
}

void AWallBuilderStairActor::RebuildMesh()
{
	if (!StairMesh) return;
	StairMesh->ClearInstances();
	if (!StairMesh->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) StairMesh->SetStaticMesh(Cube);
	}
	if (!StairMesh->GetStaticMesh()) return;

	const FVector ActorLoc = GetActorLocation();
	const FVector LS = StairParams.StartPoint - ActorLoc;
	const FVector LE = StairParams.EndPoint - ActorLoc;

	FVector Dir2D = LE - LS;
	Dir2D.Z = 0.0f;
	const float RunLength = Dir2D.Size();
	if (RunLength < 1.0f) return;
	Dir2D /= RunLength;

	const float Width = FMath::Max(1.0f, StairParams.Width);
	const float TotalH = FMath::Max(1.0f, StairParams.TotalHeight);
	const int32 N = FMath::Max(1, StairParams.StepCount);
	const float StepDepth = RunLength / static_cast<float>(N);
	const float StepHeight = TotalH / static_cast<float>(N);
	const FRotator YawRot(0.f, FMath::RadiansToDegrees(FMath::Atan2(Dir2D.Y, Dir2D.X)), 0.f);

	for (int32 i = 0; i < N; i++)
	{
		const float D0 = static_cast<float>(i) * StepDepth;
		const float D1 = static_cast<float>(i + 1) * StepDepth;
		const float Z1 = static_cast<float>(i + 1) * StepHeight;
		const FVector Center = LS + Dir2D * ((D0 + D1) * 0.5f) + FVector(0, 0, Z1 * 0.5f);
		const FTransform Xform(YawRot, Center,
			FVector(StepDepth / 100.0f, Width / 100.0f, Z1 / 100.0f));
		StairMesh->AddInstance(Xform);
	}

	StairMesh->SetCollisionEnabled(bCreatePhysicsCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	if (StairParams.StairMaterial) StairMesh->SetMaterial(0, StairParams.StairMaterial);
	UpdateCollisionBox();
}

void AWallBuilderStairActor::UpdateCollisionBox()
{
	if (!CollisionBox) return;
	const FVector ActorLoc = GetActorLocation();
	const FVector LS = StairParams.StartPoint - ActorLoc;
	const FVector LE = StairParams.EndPoint - ActorLoc;
	FVector Dir2D = LE - LS;
	Dir2D.Z = 0.f;
	const float RunLength = Dir2D.Size();
	if (RunLength < 1.0f) return;
	Dir2D /= RunLength;
	const FVector Right = FVector::CrossProduct(FVector::UpVector, Dir2D);
	const float Hw = FMath::Max(1.0f, StairParams.Width) * 0.5f;
	const FVector MinPoint = LS - Right * Hw;
	FVector MaxPoint = LS + Dir2D * RunLength + Right * Hw;
	MaxPoint.Z = FMath::Max(1.0f, StairParams.TotalHeight);
	CollisionBox->SetBoxExtent((MaxPoint - MinPoint) * 0.5f);
}

#if WITH_EDITOR
void AWallBuilderStairActor::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	RebuildMesh();
}

void AWallBuilderStairActor::PostEditMove(bool bFinished)
{
	Super::PostEditMove(bFinished);
	const FVector NewActorLoc = GetActorLocation();
	const FVector OldCenter = (StairParams.StartPoint + StairParams.EndPoint) * 0.5f;
	const FVector Delta = NewActorLoc - OldCenter;
	if (!Delta.IsNearlyZero())
	{
		StairParams.StartPoint += Delta;
		StairParams.EndPoint += Delta;
		RebuildMesh();
	}
}
#endif // WITH_EDITOR
