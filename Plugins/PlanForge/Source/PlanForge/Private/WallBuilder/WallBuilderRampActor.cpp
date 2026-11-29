// Copyright Epic Games, Inc. All Rights Reserved.
// PlanForge 合并版：斜坡改为静态网格体实例（带倾角的 Cube），不使用 ProceduralMeshComponent。

#include "WallBuilderRampActor.h"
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

AWallBuilderRampActor::AWallBuilderRampActor()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	CollisionBox->SetBoxExtent(FVector(50.0f));
	CollisionBox->SetVisibility(false);

	RampMesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("RampMesh"));
	RampMesh->SetupAttachment(CollisionBox);
	if (UStaticMesh* Cube = GetCubeMesh()) RampMesh->SetStaticMesh(Cube);
	RampMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	RampMesh->SetCollisionResponseToAllChannels(ECR_Block);
	RampMesh->SetCollisionObjectType(ECC_WorldStatic);
}

void AWallBuilderRampActor::SetRampParameters(const FRampParameters& InParams)
{
	RampParams = InParams;
	RebuildMesh();
}

void AWallBuilderRampActor::RebuildMesh()
{
	if (!RampMesh) return;
	RampMesh->ClearInstances();
	if (!RampMesh->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) RampMesh->SetStaticMesh(Cube);
	}
	if (!RampMesh->GetStaticMesh()) return;

	const FVector ActorLoc = GetActorLocation();
	const FVector LS = RampParams.StartPoint - ActorLoc;
	const FVector LE = RampParams.EndPoint - ActorLoc;
	FVector Dir2D = LE - LS;
	Dir2D.Z = 0.f;
	const float RunLength = Dir2D.Size();
	if (RunLength < 1.0f) return;
	Dir2D /= RunLength;

	const float Width = FMath::Max(1.0f, RampParams.Width);
	const float Rise = RampParams.EndHeight - RampParams.StartHeight;
	const float SlopeLength = FMath::Sqrt(RunLength * RunLength + Rise * Rise);
	const float Pitch = FMath::RadiansToDegrees(FMath::Atan2(Rise, RunLength));
	const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Dir2D.Y, Dir2D.X));
	const float Thickness = 20.0f;

	const FVector Center = LS + Dir2D * (RunLength * 0.5f)
		+ FVector(0, 0, (RampParams.StartHeight + RampParams.EndHeight) * 0.5f);
	const FRotator Rot(-Pitch, Yaw, 0.f);
	const FTransform Xform(Rot, Center,
		FVector(SlopeLength / 100.0f, Width / 100.0f, Thickness / 100.0f));
	RampMesh->AddInstance(Xform);

	RampMesh->SetCollisionEnabled(bCreatePhysicsCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	if (RampParams.RampMaterial) RampMesh->SetMaterial(0, RampParams.RampMaterial);
	UpdateCollisionBox();
}

void AWallBuilderRampActor::UpdateCollisionBox()
{
	if (!CollisionBox) return;
	const FVector ActorLoc = GetActorLocation();
	const FVector LS = RampParams.StartPoint - ActorLoc;
	const FVector LE = RampParams.EndPoint - ActorLoc;
	FVector Dir2D = LE - LS;
	Dir2D.Z = 0.f;
	const float RunLength = Dir2D.Size();
	if (RunLength < 1.0f) return;
	Dir2D /= RunLength;
	const FVector Right = FVector::CrossProduct(FVector::UpVector, Dir2D);
	const float Hw = FMath::Max(1.0f, RampParams.Width) * 0.5f;
	const FVector MinPoint = LS - Right * Hw + FVector(0, 0, FMath::Min(0.f, RampParams.StartHeight));
	FVector MaxPoint = LS + Dir2D * RunLength + Right * Hw;
	MaxPoint.Z = FMath::Max(RampParams.StartHeight, RampParams.EndHeight);
	CollisionBox->SetBoxExtent((MaxPoint - MinPoint) * 0.5f);
}

#if WITH_EDITOR
void AWallBuilderRampActor::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	RebuildMesh();
}

void AWallBuilderRampActor::PostEditMove(bool bFinished)
{
	Super::PostEditMove(bFinished);
	const FVector NewActorLoc = GetActorLocation();
	const FVector OldCenter = (RampParams.StartPoint + RampParams.EndPoint) * 0.5f;
	const FVector Delta = NewActorLoc - OldCenter;
	if (!Delta.IsNearlyZero())
	{
		RampParams.StartPoint += Delta;
		RampParams.EndPoint += Delta;
		RebuildMesh();
	}
}
#endif // WITH_EDITOR
