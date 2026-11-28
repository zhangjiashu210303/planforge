// Copyright Epic Games, Inc. All Rights Reserved.
// PlanForge 合并版：参考图平面使用引擎 Plane 静态网格体，不使用 ProceduralMeshComponent。

#include "WallBuilderFloorPlanActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "ImageUtils.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionTextureSampleParameter2D.h"
#include "Materials/Material.h"

AWallBuilderFloorPlanActor::AWallBuilderFloorPlanActor()
{
	PrimaryActorTick.bCanEverTick = false;

	QuadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("QuadMesh"));
	RootComponent = QuadMesh;
	if (UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")))
		QuadMesh->SetStaticMesh(Plane);
	QuadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	QuadMesh->SetCastShadow(false);
}

UMaterial* AWallBuilderFloorPlanActor::GetOrCreateBaseMaterial()
{
	static UMaterial* CachedMaterial = nullptr;
	if (CachedMaterial && IsValid(CachedMaterial)) return CachedMaterial;

	UMaterial* Material = NewObject<UMaterial>(GetTransientPackage(), NAME_None, RF_Public | RF_Standalone);
	if (!Material) return nullptr;

	Material->BlendMode = BLEND_Translucent;
	Material->TwoSided = true;
	Material->SetShadingModel(MSM_Unlit);

	UMaterialEditorOnlyData* EditorData = Material->GetEditorOnlyData();
	if (!EditorData)
	{
		UE_LOG(LogTemp, Warning, TEXT("FloorPlanActor: No EditorOnlyData available"));
		return nullptr;
	}

	UMaterialExpressionTextureSampleParameter2D* TexExpr = NewObject<UMaterialExpressionTextureSampleParameter2D>(Material);
	TexExpr->ParameterName = FName(TEXT("TextureParam"));
	TexExpr->SamplerType = SAMPLERTYPE_Color;
	EditorData->ExpressionCollection.Expressions.Add(TexExpr);

	UMaterialExpressionScalarParameter* OpacityParam = NewObject<UMaterialExpressionScalarParameter>(Material);
	OpacityParam->ParameterName = FName(TEXT("Opacity"));
	OpacityParam->DefaultValue = 1.0f;
	EditorData->ExpressionCollection.Expressions.Add(OpacityParam);

	EditorData->EmissiveColor.Expression = TexExpr;
	EditorData->EmissiveColor.OutputIndex = 0;
	EditorData->EmissiveColor.MaskR = 1;
	EditorData->EmissiveColor.MaskG = 1;
	EditorData->EmissiveColor.MaskB = 1;
	EditorData->EmissiveColor.MaskA = 0;

	EditorData->Opacity.Expression = OpacityParam;
	EditorData->Opacity.OutputIndex = 0;
	EditorData->Opacity.MaskA = 1;

	Material->PostEditChange();
	CachedMaterial = Material;
	return Material;
}

void AWallBuilderFloorPlanActor::GenerateQuadMesh(float Width, float Height,
	TArray<FVector>& OutVerts, TArray<int32>& OutTris,
	TArray<FVector2D>& OutUVs, TArray<FVector>& OutNormals)
{
	const float Hw = Width * 0.5f, Hh = Height * 0.5f;
	OutVerts = { FVector(-Hw,-Hh,0), FVector(Hw,-Hh,0), FVector(Hw,Hh,0), FVector(-Hw,Hh,0) };
	OutTris = { 0,2,1, 0,3,2 };
	OutUVs = { FVector2D(0,1), FVector2D(1,1), FVector2D(1,0), FVector2D(0,0) };
	OutNormals.Init(FVector::UpVector, 4);
}

bool AWallBuilderFloorPlanActor::LoadImage(const FString& FilePath)
{
	if (FilePath.IsEmpty() || !FPaths::FileExists(FilePath)) return false;

	UTexture2D* NewTexture = FImageUtils::ImportFileAsTexture2D(FilePath);
	if (!NewTexture) return false;

	NewTexture->SRGB = true;
	NewTexture->CompressionSettings = TC_EditorIcon;
	NewTexture->Filter = TF_Trilinear;
	NewTexture->UpdateResource();

	ImageTexture = NewTexture;
	ImagePixelSize = FVector2D((float)NewTexture->GetSizeX(), (float)NewTexture->GetSizeY());
	LoadedFilePath = FilePath;

	UMaterial* BaseMat = GetOrCreateBaseMaterial();
	if (!BaseMat) return false;
	MaterialInstance = UMaterialInstanceDynamic::Create(BaseMat, this);
	if (!MaterialInstance) return false;
	MaterialInstance->SetTextureParameterValue(FName(TEXT("TextureParam")), ImageTexture);
	QuadMesh->SetMaterial(0, MaterialInstance);

	RebuildQuad();
	SetOpacity(CurrentOpacity);
	return true;
}

void AWallBuilderFloorPlanActor::RebuildQuad()
{
	if (!QuadMesh) return;
	if (!ImageTexture)
	{
		QuadMesh->SetVisibility(false);
		return;
	}
	QuadMesh->SetVisibility(true);
	if (!QuadMesh->GetStaticMesh())
	{
		if (UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")))
			QuadMesh->SetStaticMesh(Plane);
	}

	const float Aspect = ImagePixelSize.Y > 0 ? ImagePixelSize.X / ImagePixelSize.Y : 1.0f;
	const float Width = CurrentScaleCm;
	const float Height = CurrentScaleCm / Aspect;

	QuadMesh->SetRelativeLocation(FVector(CurrentPosition.X, CurrentPosition.Y, CurrentHeight));
	QuadMesh->SetRelativeRotation(FRotator::ZeroRotator);
	QuadMesh->SetRelativeScale3D(FVector(Width / 100.0f, Height / 100.0f, 1.0f));
}

void AWallBuilderFloorPlanActor::SetOpacity(float Opacity)
{
	CurrentOpacity = FMath::Clamp(Opacity, 0.f, 1.f);
	if (MaterialInstance)
		MaterialInstance->SetScalarParameterValue(FName(TEXT("Opacity")), CurrentOpacity);
}

void AWallBuilderFloorPlanActor::SetImageScale(float ScaleCm)
{
	CurrentScaleCm = FMath::Max(1.0f, ScaleCm);
	RebuildQuad();
}

void AWallBuilderFloorPlanActor::SetImagePosition(const FVector2D& Position)
{
	CurrentPosition = Position;
	RebuildQuad();
}

void AWallBuilderFloorPlanActor::SetHeight(float InHeight)
{
	CurrentHeight = InHeight;
	RebuildQuad();
}
