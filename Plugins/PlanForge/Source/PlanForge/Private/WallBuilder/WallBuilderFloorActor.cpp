// Copyright Epic Games, Inc. All Rights Reserved.
// PlanForge 合并版：多边形楼板使用 UInstancedStaticMeshComponent + Cube 扫描线拆分，不使用 ProceduralMeshComponent。

#include "WallBuilderFloorActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"

namespace
{
	UStaticMesh* GetCubeMesh()
	{
		return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
}

AWallBuilderFloorActor::AWallBuilderFloorActor()
{
	PrimaryActorTick.bCanEverTick = false;

	FloorMesh = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("FloorMesh"));
	RootComponent = FloorMesh;
	if (UStaticMesh* Cube = GetCubeMesh()) FloorMesh->SetStaticMesh(Cube);
	FloorMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	FloorMesh->SetCollisionResponseToAllChannels(ECR_Block);
}

void AWallBuilderFloorActor::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (!FloorMesh->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) FloorMesh->SetStaticMesh(Cube);
	}
}

void AWallBuilderFloorActor::SetFloorParameters(const FFloorParameters& InParams)
{
	FloorParams = InParams;
	RebuildMesh();
}

void AWallBuilderFloorActor::SetVertices(const TArray<FVector>& InVertices)
{
	Vertices = InVertices;
	RebuildMesh();
}

void AWallBuilderFloorActor::AddVertex(const FVector& Vertex)
{
	Vertices.Add(Vertex);
	RebuildMesh();
}

void AWallBuilderFloorActor::UpdateVertex(int32 Index, const FVector& NewVertex)
{
	if (Vertices.IsValidIndex(Index))
	{
		Vertices[Index] = NewVertex;
		RebuildMesh();
	}
}

bool AWallBuilderFloorActor::IsPolygonValid() const
{
	if (Vertices.Num() < 3) return false;
	float MinX = MAX_flt, MaxX = -MAX_flt, MinY = MAX_flt, MaxY = -MAX_flt;
	for (const FVector& V : Vertices)
	{
		MinX = FMath::Min(MinX, V.X); MaxX = FMath::Max(MaxX, V.X);
		MinY = FMath::Min(MinY, V.Y); MaxY = FMath::Max(MaxY, V.Y);
	}
	return (MaxX - MinX) > 0.1f && (MaxY - MinY) > 0.1f;
}

TArray<int32> AWallBuilderFloorActor::Triangulate() const
{
	TArray<int32> Tris;
	if (Vertices.Num() < 3) return Tris;
	for (int32 i = 1; i < Vertices.Num() - 1; i++)
	{
		Tris.Add(0); Tris.Add(i); Tris.Add(i + 1);
	}
	return Tris;
}

FVector AWallBuilderFloorActor::GetFloorCenter() const
{
	if (Vertices.Num() == 0) return FVector::ZeroVector;
	FVector Sum = FVector::ZeroVector;
	for (const FVector& V : Vertices) Sum += V;
	return Sum / static_cast<float>(Vertices.Num());
}

void AWallBuilderFloorActor::RebuildMesh()
{
	if (!FloorMesh) return;
	FloorMesh->ClearInstances();
	if (!IsPolygonValid()) return;
	if (!FloorMesh->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) FloorMesh->SetStaticMesh(Cube);
	}
	if (!FloorMesh->GetStaticMesh()) return;

	// 以顶点 Y 值切分扫描带，每条带内求与多边形边的交点，转成盒体实例。
	TArray<float> Ys;
	for (const FVector& V : Vertices) Ys.Add(V.Y);
	Ys.Sort();
	TArray<float> UniqueYs;
	for (float Y : Ys)
	{
		if (UniqueYs.Num() == 0 || Y - UniqueYs.Last() > 0.05f) UniqueYs.Add(Y);
	}
	if (UniqueYs.Num() < 2) return;

	const float Thickness = FMath::Max(1.0f, FloorParams.Thickness);
	const float Z = FloorParams.Height;
	const int32 N = Vertices.Num();

	auto AddBox = [&](float CX, float CY, float SX, float SY)
	{
		if (SX <= 0.05f || SY <= 0.05f) return;
		const FTransform Xform(FRotator::ZeroRotator,
			FVector(CX, CY, Z),
			FVector(SX / 100.0f, SY / 100.0f, Thickness / 100.0f));
		FloorMesh->AddInstance(Xform);
	};

	for (int32 b = 0; b < UniqueYs.Num() - 1; b++)
	{
		const float Y0 = UniqueYs[b], Y1 = UniqueYs[b + 1];
		const float MidY = (Y0 + Y1) * 0.5f;
		TArray<float> Xs;
		for (int32 e = 0; e < N; e++)
		{
			const FVector& A = Vertices[e];
			const FVector& B = Vertices[(e + 1) % N];
			const float YA = A.Y, YB = B.Y;
			if (FMath::IsNearlyEqual(YA, YB)) continue;
			if (MidY < FMath::Min(YA, YB) || MidY >= FMath::Max(YA, YB)) continue;
			const float T = (MidY - YA) / (YB - YA);
			Xs.Add(FMath::Lerp(A.X, B.X, T));
		}
		Xs.Sort();
		for (int32 k = 0; k + 1 < Xs.Num(); k += 2)
		{
			const float Left = Xs[k], Right = Xs[k + 1];
			AddBox((Left + Right) * 0.5f, MidY, Right - Left, Y1 - Y0);
		}
	}

	if (FloorParams.FloorMaterial)
		FloorMesh->SetMaterial(0, FloorParams.FloorMaterial);
}
