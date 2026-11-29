// Copyright Epic Games, Inc. All Rights Reserved.
// PlanForge 合并版：全局使用静态网格体（UInstancedStaticMeshComponent），不依赖 ProceduralMeshComponent。

#include "WallBuilderWallActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	UStaticMesh* GetCubeMesh()
	{
		return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	}
}

AWallBuilderWallActor::AWallBuilderWallActor()
{
	PrimaryActorTick.bCanEverTick = false;

	WallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WallMesh"));
	RootComponent = WallMesh;
	WallMesh->SetVisibility(false);
	WallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	WallInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("WallInstances"));
	WallInstances->SetupAttachment(RootComponent);
	if (UStaticMesh* Cube = GetCubeMesh())
	{
		WallMesh->SetStaticMesh(Cube);
		WallInstances->SetStaticMesh(Cube);
	}
	WallInstances->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	WallInstances->SetCollisionResponseToAllChannels(ECR_Block);

	WallParams.Height = 300.0f;
	WallParams.Thickness = 20.0f;
}

void AWallBuilderWallActor::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (!WallInstances->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh())
		{
			WallMesh->SetStaticMesh(Cube);
			WallInstances->SetStaticMesh(Cube);
		}
	}
}

FVector AWallBuilderWallActor::GetWallDirection() const
{
	FVector Dir = WallParams.EndPoint - WallParams.StartPoint;
	Dir.Z = 0.0f;
	float Len = Dir.Size();
	return Len > 0.01f ? Dir / Len : FVector::ForwardVector;
}

float AWallBuilderWallActor::GetWallLength() const
{
	FVector Dir = WallParams.EndPoint - WallParams.StartPoint;
	Dir.Z = 0.0f;
	return Dir.Size();
}

void AWallBuilderWallActor::SetWallParameters(const FWallParameters& InParams)
{
	WallParams = InParams;

	if (!WallInstances->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) WallInstances->SetStaticMesh(Cube);
	}

	const FVector Center = (WallParams.StartPoint + WallParams.EndPoint) * 0.5f;
	const FVector Direction = WallParams.EndPoint - WallParams.StartPoint;
	SetActorLocation(FVector(Center.X, Center.Y, WallParams.StartPoint.Z + WallParams.Height * 0.5f));
	if (Direction.Size2D() > 0.1f)
		SetActorRotation(FRotationMatrix::MakeFromX(Direction.GetSafeNormal2D()).Rotator());

	RebuildMesh();
}

// ===== 开洞操作 =====

void AWallBuilderWallActor::AddOpening(const FWallOpening& Opening)
{
	Openings.Add(Opening);
	RebuildMesh();
}

void AWallBuilderWallActor::RemoveOpening(int32 Index)
{
	if (!Openings.IsValidIndex(Index)) return;
	Openings.RemoveAt(Index);
	RebuildMesh();
}

void AWallBuilderWallActor::UpdateOpening(int32 Index, const FWallOpening& NewOpening)
{
	if (!Openings.IsValidIndex(Index)) return;
	Openings[Index] = NewOpening;
	RebuildMesh();
}

void AWallBuilderWallActor::ClearOpenings()
{
	Openings.Empty();
	RebuildMesh();
}

// ===== RebuildMesh：用 Cube 实例拼出墙体 + 洞口 =====

void AWallBuilderWallActor::RebuildMesh()
{
	if (!WallInstances) return;
	WallInstances->ClearInstances();

	const float Length = GetWallLength();
	if (Length < 0.1f) return;
	if (!WallInstances->GetStaticMesh())
	{
		if (UStaticMesh* Cube = GetCubeMesh()) WallInstances->SetStaticMesh(Cube);
	}
	if (!WallInstances->GetStaticMesh()) return;

	const float HalfLen = Length * 0.5f;
	const float Thickness = FMath::Max(1.0f, WallParams.Thickness);
	const float H = FMath::Max(1.0f, WallParams.Height);
	const float H2 = H * 0.5f;

	struct FLocalOp { float L, R, B, T; };
	TArray<FLocalOp> LocalOps;
	for (const FWallOpening& Op : Openings)
	{
		const float Cx = FMath::Clamp(Op.Position, 0.0f, Length) - HalfLen;
		const float Left = FMath::Clamp(Cx - Op.Width * 0.5f, -HalfLen, HalfLen);
		const float Right = FMath::Clamp(Cx + Op.Width * 0.5f, -HalfLen, HalfLen);
		const float Bottom = FMath::Clamp(Op.ZOffset - H2, -H2, H2);
		const float Top = FMath::Clamp(Op.ZOffset + Op.Height - H2, -H2, H2);
		if (Right - Left > 0.1f && Top - Bottom > 0.1f)
			LocalOps.Add({ Left, Right, Bottom, Top });
	}

	// X 断点：墙体按洞口切成若干段
	TArray<float> Breaks;
	Breaks.Add(-HalfLen);
	Breaks.Add(HalfLen);
	for (const FLocalOp& LO : LocalOps) { Breaks.Add(LO.L); Breaks.Add(LO.R); }
	Breaks.Sort();

	auto OverlapsOp = [&](float X1, float X2) -> int32
	{
		for (int32 i = 0; i < LocalOps.Num(); i++)
			if (X1 < LocalOps[i].R - 0.01f && X2 > LocalOps[i].L + 0.01f) return i;
		return -1;
	};

	auto AddBox = [&](float CX, float CY, float CZ, float SX, float SY, float SZ)
	{
		if (SX <= 0.05f || SY <= 0.05f || SZ <= 0.05f) return;
		const FTransform Xform(FRotator::ZeroRotator,
			FVector(CX, CY, CZ),
			FVector(SX / 100.0f, SY / 100.0f, SZ / 100.0f));
		WallInstances->AddInstance(Xform);
	};

	for (int32 i = 0; i < Breaks.Num() - 1; i++)
	{
		const float X1 = Breaks[i], X2 = Breaks[i + 1];
		const float SegLen = X2 - X1;
		if (SegLen < 0.1f) continue;
		const float CX = (X1 + X2) * 0.5f;

		const int32 OpI = OverlapsOp(X1, X2);
		if (OpI < 0)
		{
			AddBox(CX, 0.f, 0.f, SegLen, Thickness, H);
			continue;
		}

		const FLocalOp& LO = LocalOps[OpI];
		if (LO.B > -H2 + 0.1f)
			AddBox(CX, 0.f, (-H2 + LO.B) * 0.5f, SegLen, Thickness, LO.B + H2);
		if (LO.T < H2 - 0.1f)
			AddBox(CX, 0.f, (LO.T + H2) * 0.5f, SegLen, Thickness, H2 - LO.T);
	}

	// 斜切角保留为参数（供相邻墙检测/吸附使用）；静态网格模式下墙角由盒体重叠自然闭合。
	if (UMaterialInterface* Mat = WallParams.WallMaterial ? WallParams.WallMaterial : WallMesh->GetMaterial(0))
		WallInstances->SetMaterial(0, Mat);
}

#if WITH_EDITOR
void AWallBuilderWallActor::PostEditMove(bool bFinished)
{
	Super::PostEditMove(bFinished);

	FVector NewActorLoc = GetActorLocation();
	FVector OldCenter = (WallParams.StartPoint + WallParams.EndPoint) * 0.5f;
	FVector Delta = NewActorLoc - FVector(OldCenter.X, OldCenter.Y, WallParams.StartPoint.Z + WallParams.Height * 0.5f);

	if (!Delta.IsNearlyZero())
	{
		WallParams.StartPoint += Delta;
		WallParams.EndPoint += Delta;
		RebuildMesh();
	}
}
#endif // WITH_EDITOR

// ===== 墙角斜切 =====

void AWallBuilderWallActor::UpdateMiterAngles()
{
	if (!GetWorld() || !WallParams.bAutoMiter)
		return;

	UWorld* World = GetWorld();
	float Threshold = WallParams.Thickness * 1.5f; // 相邻判定阈值

	FVector MyStart = WallParams.StartPoint; MyStart.Z = 0;
	FVector MyEnd = WallParams.EndPoint; MyEnd.Z = 0;
	FVector MyDir = (MyEnd - MyStart).GetSafeNormal();

	// 查找起始端相邻墙体
	float StartMiter = 0.0f;
	float EndMiter = 0.0f;

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(World, AWallBuilderWallActor::StaticClass(), FoundActors);
	for (AActor* FoundActor : FoundActors)
	{
		AWallBuilderWallActor* OtherWall = Cast<AWallBuilderWallActor>(FoundActor);
		if (!OtherWall || OtherWall == this) continue;

		const FWallParameters& OtherParams = OtherWall->GetWallParameters();
		FVector OtherStart = OtherParams.StartPoint; OtherStart.Z = 0;
		FVector OtherEnd = OtherParams.EndPoint; OtherEnd.Z = 0;
		FVector OtherDir = (OtherEnd - OtherStart).GetSafeNormal();

		// 检查起始端是否连接
		float DistToStart = FMath::Min(FVector::Dist(MyStart, OtherStart), FVector::Dist(MyStart, OtherEnd));
		if (DistToStart < Threshold)
		{
			// 判断另一面墙的哪个端点连接，并获取指向连接点的方向
			FVector OtherDirAtJoint;
			if (FVector::Dist(MyStart, OtherStart) < Threshold)
				OtherDirAtJoint = (OtherEnd - OtherStart).GetSafeNormal(); // OtherStart连接，方向背向连接点
			else
				OtherDirAtJoint = (OtherStart - OtherEnd).GetSafeNormal(); // OtherEnd连接，方向背向连接点

			// MyDir 是背向起始端的，OtherDirAtJoint 也是背向连接点的
			// 计算两面墙在连接点处的夹角
			float Dot = FVector::DotProduct(MyDir, OtherDirAtJoint);
			float AngleRad = FMath::Acos(FMath::Clamp(Dot, -1.0f, 1.0f));
			float AngleDeg = FMath::RadiansToDegrees(AngleRad);

			// 斜切角度 = (180 - 夹角) / 2
			StartMiter = -(180.0f - AngleDeg) * 0.5f;

			// 判断内角还是外角
			FVector Cross = FVector::CrossProduct(MyDir, OtherDirAtJoint);
			if (Cross.Z > 0) StartMiter = -StartMiter;
		}

		// 检查末端是否连接
		float DistToEnd = FMath::Min(FVector::Dist(MyEnd, OtherStart), FVector::Dist(MyEnd, OtherEnd));
		if (DistToEnd < Threshold)
		{
			FVector OtherDirAtJoint;
			if (FVector::Dist(MyEnd, OtherStart) < Threshold)
				OtherDirAtJoint = (OtherEnd - OtherStart).GetSafeNormal();
			else
				OtherDirAtJoint = (OtherStart - OtherEnd).GetSafeNormal();

			// MyDir 在末端是指向末端的，需要反转
			FVector MyDirAtEnd = -MyDir;
			float Dot = FVector::DotProduct(MyDirAtEnd, OtherDirAtJoint);
			float AngleRad = FMath::Acos(FMath::Clamp(Dot, -1.0f, 1.0f));
			float AngleDeg = FMath::RadiansToDegrees(AngleRad);

			EndMiter = -(180.0f - AngleDeg) * 0.5f;
			FVector Cross = FVector::CrossProduct(MyDirAtEnd, OtherDirAtJoint);
			if (Cross.Z > 0) EndMiter = -EndMiter;
		}
	}

	WallParams.StartMiterAngle = StartMiter;
	WallParams.EndMiterAngle = EndMiter;
}

void AWallBuilderWallActor::UpdateWallAndNeighbors(AWallBuilderWallActor* TargetWall, UWorld* World)
{
	if (!TargetWall || !World) return;

	float Threshold = TargetWall->GetWallParameters().Thickness * 1.5f;
	FVector TargetStart = TargetWall->WallParams.StartPoint; TargetStart.Z = 0;
	FVector TargetEnd = TargetWall->WallParams.EndPoint; TargetEnd.Z = 0;

	// 更新目标墙
	TargetWall->UpdateMiterAngles();
	TargetWall->RebuildMesh();

	// 更新相邻墙
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(World, AWallBuilderWallActor::StaticClass(), FoundActors);
	for (AActor* FoundActor : FoundActors)
	{
		AWallBuilderWallActor* OtherWall = Cast<AWallBuilderWallActor>(FoundActor);
		if (!OtherWall || OtherWall == TargetWall) continue;

		FVector OtherStart = OtherWall->WallParams.StartPoint; OtherStart.Z = 0;
		FVector OtherEnd = OtherWall->WallParams.EndPoint; OtherEnd.Z = 0;

		float Dist = FMath::Min(
			FMath::Min(FVector::Dist(TargetStart, OtherStart), FVector::Dist(TargetStart, OtherEnd)),
			FMath::Min(FVector::Dist(TargetEnd, OtherStart), FVector::Dist(TargetEnd, OtherEnd))
		);

		if (Dist < Threshold)
		{
			OtherWall->UpdateMiterAngles();
			OtherWall->RebuildMesh();
		}
	}
}
