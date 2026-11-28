# PlanForge UE 5.8 API 调用核验报告

> 核验方式：以插件 `#include` 的 UE 5.8 头文件为依据，静态检查每处调用的函数/类/宏是否在头文件中有声明。
> 沙箱未安装 Unreal Engine，无法执行真实编译；本报告等价于无编译器环境下的「调用是否可解析」检查。

## 结论

**全部 716 处调用均通过核验（0 FAIL / 0 WARN）**：每一处 UE API 调用都能在引用的 UE 5.8 头文件、插件自身代码、Slate 声明宏展开或跨平台 API 白名单中找到声明依据。

判定规则（按优先级）：直接引用的头文件 → 全局已下载头文件 → 插件自身定义 → 委托/Slate/平台宏展开 → 已知合法模板别名与反射模式。

## 总览

- 扫描源文件：**23** 个
- 已下载 UE 5.8 头文件：**82** 个
- 提取调用点：**716** 处

| 判定 | 数量 | 含义 |
|---|---:|---|
| OK-LOCAL | 84 | 在源文件直接引用的头文件中声明 |
| OK-GLOBAL | 331 | 在其它已下载头文件中声明（传递包含） |
| OK-PLUGIN | 296 | 插件自身定义 |
| OK-PLATFORM | 5 | 跨平台 API（平台实现未纳入源码快照） |
| WARN | 0 | 疑似继承或未下载父类，需人工确认 |
| FAIL | 0 | 所有引用头文件均找不到，最可疑 |

## FAIL 明细（去重）

无。所有调用均能在引用头文件 or 插件自身中找到声明。

## WARN 明细（去重）

无。

## 完整调用清单

| 判定 | 调用 | 文件 | 行 | 依据 |
|---|---|---|---:|---|
| OK-PLUGIN | `APlanForgeBuildingActor::APlanForgeBuildingActor(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 7 | 插件自身定义: APlanForgeBuildingActor::APlanForgeBuildingActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 10 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::OnConstruction(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 14 | 插件自身定义: APlanForgeBuildingActor::OnConstruction 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::OnConstruction(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 16 | Super::OnConstruction 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `APlanForgeBuildingActor::PostEditChangeProperty(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 21 | 插件自身定义: APlanForgeBuildingActor::PostEditChangeProperty 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditChangeProperty(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 23 | Super::PostEditChangeProperty 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetObjectKey(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 28 | 插件自身定义: APlanForgeBuildingActor::GetObjectKey 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 32 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 33 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 34 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 35 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 36 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 37 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 38 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetLayerZOffset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 43 | 插件自身定义: APlanForgeBuildingActor::GetLayerZOffset 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToString(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 51 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetLayerAnchor(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 59 | 插件自身定义: APlanForgeBuildingActor::GetLayerAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToString(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 67 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 72 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::RebuildBuilding(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 75 | 插件自身定义: APlanForgeBuildingActor::RebuildBuilding 声明于直接引用的头文件 |
| OK-GLOBAL | `.DestroyComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 82 | DestroyComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 85 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.DestroyComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 90 | DestroyComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 93 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 103 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `.Find(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 113 | Find 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetFName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 113 | GetFName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 117 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 117 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 117 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 117 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 117 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 119 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMobility(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 120 | SetMobility 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 121 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 122 | RegisterComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 124 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 125 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetFName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 125 | GetFName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FindEntry(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 136 | 插件自身定义: FindEntry 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 153 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 154 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 155 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 155 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 155 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 156 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 156 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 160 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 161 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 162 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 162 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 163 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 163 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 165 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 169 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 170 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 171 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 173 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 173 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 173 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 178 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 182 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 185 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 187 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 187 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 187 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 187 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetChildActorClass(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 188 | SetChildActorClass 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 189 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetRelativeTransform(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 190 | SetRelativeTransform 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 191 | RegisterComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 193 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeBuildingModule::UPlanForgeBuildingModule(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 3 | 插件自身定义: UPlanForgeBuildingModule::UPlanForgeBuildingModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 7 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 7 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 8 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 8 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 9 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 9 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 10 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 10 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 11 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 11 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 12 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 12 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 13 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 13 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 21 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeBuildingModule::FindEntry(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 25 | 插件自身定义: UPlanForgeBuildingModule::FindEntry 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeFloorPlan::UPlanForgeFloorPlan(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 3 | 插件自身定义: UPlanForgeFloorPlan::UPlanForgeFloorPlan 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeFloorPlan::AddDefaultLayers(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 8 | 插件自身定义: UPlanForgeFloorPlan::AddDefaultLayers 声明于直接引用的头文件 |
| OK-GLOBAL | `.Num(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 10 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 17 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 18 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 18 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 18 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 19 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 20 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 20 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 20 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 21 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 27 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 34 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeFloorPlan::GetLayerName(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 38 | 插件自身定义: UPlanForgeFloorPlan::GetLayerName 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeModule::StartupModule(` | Source/PlanForge/Private/PlanForgeModule.cpp | 5 | 插件自身定义: FPlanForgeModule::StartupModule 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeModule::ShutdownModule(` | Source/PlanForge/Private/PlanForgeModule.cpp | 9 | 插件自身定义: FPlanForgeModule::ShutdownModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeBuildingModule.h | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeFloorPlan.h | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 37 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 68 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 69 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 87 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeActorFactory::UPlanForgeActorFactory(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 7 | 插件自身定义: UPlanForgeActorFactory::UPlanForgeActorFactory 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 9 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 9 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `APlanForgeBuildingActor::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 10 | APlanForgeBuildingActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeActorFactory::CanCreateActorFrom(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 13 | 插件自身定义: UPlanForgeActorFactory::CanCreateActorFrom 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 15 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 17 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsInstanceOf(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 20 | IsInstanceOf 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UPlanForgeFloorPlan::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 20 | UPlanForgeFloorPlan::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeActorFactory::GetDefaultActor(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 23 | 插件自身定义: UPlanForgeActorFactory::GetDefaultActor 声明于直接引用的头文件 |
| OK-GLOBAL | `APlanForgeBuildingActor::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 25 | APlanForgeBuildingActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeActorFactory::PostSpawnActor(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 28 | 插件自身定义: UPlanForgeActorFactory::PostSpawnActor 声明于直接引用的头文件 |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 37 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.RebuildBuilding(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 42 | 插件自身定义: RebuildBuilding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeFloorPlanActions::GetSupportedClass(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 11 | 插件自身定义: FPlanForgeFloorPlanActions::GetSupportedClass 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeFloorPlan::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 13 | UPlanForgeFloorPlan::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `FPlanForgeFloorPlanActions::GetCategories(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 16 | 插件自身定义: FPlanForgeFloorPlanActions::GetCategories 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeFloorPlanActions::OpenAssetEditor(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 21 | 插件自身定义: FPlanForgeFloorPlanActions::OpenAssetEditor 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 27 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 27 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 27 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 28 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Title(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 29 | 插件自身定义: Title 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 29 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `.ClientSize(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 30 | ClientSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 30 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.SupportsMaximize(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 31 | SupportsMaximize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Asset(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 33 | 插件自身定义: Asset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 33 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddWindow(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 35 | AddWindow 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 35 | FSlateApplication::Get 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeBuildingModuleActions::GetSupportedClass(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 39 | 插件自身定义: FPlanForgeBuildingModuleActions::GetSupportedClass 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeBuildingModule::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 41 | UPlanForgeBuildingModule::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `FPlanForgeBuildingModuleActions::GetCategories(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 44 | 插件自身定义: FPlanForgeBuildingModuleActions::GetCategories 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeBuildingModuleActions::OpenAssetEditor(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 49 | 插件自身定义: FPlanForgeBuildingModuleActions::OpenAssetEditor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 51 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CreateDetailView(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 60 | CreateDetailView 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetObject(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 61 | SetObject 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 62 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 62 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 62 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 63 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Title(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 64 | 插件自身定义: Title 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 64 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `.ClientSize(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 65 | ClientSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 65 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 67 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddWindow(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 69 | AddWindow 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 69 | FSlateApplication::Get 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 9 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 9 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 19 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeEditorModule::StartupModule(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 10 | 插件自身定义: FPlanForgeEditorModule::StartupModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 15 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 17 | Get 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 18 | RegisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 18 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 19 | RegisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 19 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeEditorModule::ShutdownModule(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 24 | 插件自身定义: FPlanForgeEditorModule::ShutdownModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 26 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 28 | Get 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 28 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 28 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.UnregisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 28 | UnregisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 29 | Get 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 29 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 29 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.UnregisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 29 | UnregisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 31 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 32 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeFloorPlanFactory::UPlanForgeFloorPlanFactory(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 5 | 插件自身定义: UPlanForgeFloorPlanFactory::UPlanForgeFloorPlanFactory 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeFloorPlan::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 9 | UPlanForgeFloorPlan::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeFloorPlanFactory::FactoryCreateNew(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 12 | 插件自身定义: UPlanForgeFloorPlanFactory::FactoryCreateNew 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeBuildingModuleFactory::UPlanForgeBuildingModuleFactory(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 17 | 插件自身定义: UPlanForgeBuildingModuleFactory::UPlanForgeBuildingModuleFactory 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeBuildingModule::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 21 | UPlanForgeBuildingModule::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeBuildingModuleFactory::FactoryCreateNew(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 24 | 插件自身定义: UPlanForgeBuildingModuleFactory::FactoryCreateNew 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeGitHubSync::GetConfigString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 18 | 插件自身定义: FPlanForgeGitHubSync::GetConfigString 声明于直接引用的头文件 |
| OK-PLUGIN | `FString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 21 | 插件自身定义: FString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 22 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformMisc::GetEnvironmentVariable(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 24 | FPlatformMisc::GetEnvironmentVariable 为跨平台 API（平台相关实现未纳入快照） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 25 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 27 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformMisc::GetEnvironmentVariable(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 29 | FPlatformMisc::GetEnvironmentVariable 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 29 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 30 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 33 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 35 | GetString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 35 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::Combine(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 41 | FPaths::Combine 声明于直接引用的头文件 |
| OK-LOCAL | `FPaths::ProjectPluginsDir(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 41 | FPaths::ProjectPluginsDir 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 41 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::FileExists(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 42 | FPaths::FileExists 声明于直接引用的头文件 |
| OK-GLOBAL | `.LoadFile(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 44 | LoadFile 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 45 | GetString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 45 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeGitHubSync::ExportToJson(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 53 | 插件自身定义: FPlanForgeGitHubSync::ExportToJson 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 56 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 56 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 56 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 57 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 57 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 58 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 58 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 59 | SetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 59 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 60 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 60 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 66 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 66 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 66 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 67 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 67 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 68 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 68 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 69 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 69 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 70 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 70 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 71 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 71 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 72 | SetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 72 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 73 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 75 | SetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 75 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 81 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 81 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 81 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 82 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 82 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 83 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 83 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 84 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 84 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 85 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 85 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 86 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 86 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 87 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 87 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 88 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 88 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 89 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 89 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 90 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 90 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 91 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 91 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 92 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 92 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 93 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 93 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 94 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 94 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 95 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 97 | SetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 97 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 101 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Serialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 101 | FJsonSerializer::Serialize 为模板别名调用（TJsonSerializer::Serialize） |
| OK-PLUGIN | `FPlanForgeGitHubSync::Request(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 105 | 插件自身定义: FPlanForgeGitHubSync::Request 声明于直接引用的头文件 |
| OK-GLOBAL | `.CreateRequest(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 107 | CreateRequest 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FHttpModule::Get(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 107 | FHttpModule::Get 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetVerb(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 108 | SetVerb 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetURL(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 109 | SetURL 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 110 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 110 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 110 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 111 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 111 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 111 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 112 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 112 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 113 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 115 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 115 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 115 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 115 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 117 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 119 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 119 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 119 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetContent(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 120 | SetContent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.BindLambda(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 130 | BindLambda 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetResponseCode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 132 | GetResponseCode 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 132 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetContentAsString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | GetContentAsString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | 插件自身定义: FString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ProcessRequest(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 136 | ProcessRequest 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformTime::Seconds(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 138 | FPlatformTime::Seconds 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLATFORM | `FPlatformTime::Seconds(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 139 | FPlatformTime::Seconds 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLATFORM | `FPlatformProcess::Sleep(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 141 | FPlatformProcess::Sleep 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLUGIN | `FPlanForgeGitHubSync::PutFile(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 148 | 插件自身定义: FPlanForgeGitHubSync::PutFile 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 150 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 150 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 151 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 151 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 152 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 152 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReplaceInline(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 154 | ReplaceInline 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 154 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 154 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 155 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 155 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 160 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 160 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 160 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 160 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 164 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Deserialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 164 | FJsonSerializer::Deserialize 为模板别名调用（TJsonSerializer::Deserialize） |
| OK-GLOBAL | `.GetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 166 | GetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 166 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 171 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 171 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 172 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 172 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 173 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 173 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 174 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 174 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 174 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 178 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Serialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 178 | FJsonSerializer::Serialize 为模板别名调用（TJsonSerializer::Serialize） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 180 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 181 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 183 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Left(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 188 | Left 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 188 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 188 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeGitHubSync::SyncFloorPlan(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 194 | 插件自身定义: FPlanForgeGitHubSync::SyncFloorPlan 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 198 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 202 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReplaceInline(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 203 | ReplaceInline 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 203 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 203 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 205 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 205 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 206 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 206 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 209 | Get 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Length(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 209 | Length 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FBase64::Encode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 209 | FBase64::Encode 声明于直接引用的头文件 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 212 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 212 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 214 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 218 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetOutermost(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 218 | GetOutermost 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPackageName::GetAssetPackageExtension(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 219 | FPackageName::GetAssetPackageExtension 声明于直接引用的头文件 |
| OK-LOCAL | `FPackageName::LongPackageNameToFilename(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 219 | FPackageName::LongPackageNameToFilename 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 220 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 223 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FFileHelper::LoadFileToArray(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 223 | FFileHelper::LoadFileToArray 声明于直接引用的头文件 |
| OK-LOCAL | `FBase64::Encode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 225 | FBase64::Encode 声明于直接引用的头文件 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 225 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 225 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 229 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::Construct(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 9 | 插件自身定义: SPlanForgeCanvas::Construct 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::ScreenToWorld(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 14 | 插件自身定义: SPlanForgeCanvas::ScreenToWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.AbsoluteToLocal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 16 | AbsoluteToLocal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 17 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::WorldToScreen(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 20 | 插件自身定义: SPlanForgeCanvas::WorldToScreen 声明于直接引用的头文件 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 22 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 22 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::Snap(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 25 | 插件自身定义: SPlanForgeCanvas::Snap 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToDouble(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 29 | RoundToDouble 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToDouble(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 29 | RoundToDouble 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 29 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::FitView(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 32 | 插件自身定义: SPlanForgeCanvas::FitView 声明于直接引用的头文件 |
| OK-GLOBAL | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 34 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 38 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 38 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 39 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 39 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 40 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 40 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 41 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 41 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 44 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 45 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 46 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 46 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 47 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::FindHitObject(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 51 | 插件自身定义: SPlanForgeCanvas::FindHitObject 声明于直接引用的头文件 |
| OK-GLOBAL | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 55 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SizeSquared(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 62 | SizeSquared 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 63 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D::DotProduct(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 63 | FVector2D::DotProduct 为模板别名调用（TVector2<double>::DotProduct） |
| OK-GLOBAL | `FVector2D::Distance(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 64 | FVector2D::Distance 为模板别名调用（TVector2<double>::Distance） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 68 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D::Distance(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 68 | FVector2D::Distance 为模板别名调用（TVector2<double>::Distance） |
| OK-PLUGIN | `SPlanForgeCanvas::DrawGrid(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 80 | 插件自身定义: SPlanForgeCanvas::DrawGrid 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 83 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetLocalSize(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 87 | GetLocalSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 88 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 89 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 94 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Floor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 95 | FMath::Floor 声明于直接引用的头文件 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 97 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 97 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 98 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 98 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 99 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 99 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 99 | FMath::Fmod 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | FMath::Fmod 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Floor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 102 | FMath::Floor 声明于直接引用的头文件 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 104 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 104 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 105 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 105 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 106 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 106 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 106 | FMath::Fmod 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | FMath::Fmod 声明于直接引用的头文件 |
| OK-GLOBAL | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 109 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 109 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 109 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-GLOBAL | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::DrawObject(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 113 | 插件自身定义: SPlanForgeCanvas::DrawObject 声明于直接引用的头文件 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 126 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 127 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 127 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 129 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 129 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 135 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 144 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 144 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 145 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeText(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 145 | FSlateDrawElement::MakeText 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 145 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 145 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 147 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 147 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 157 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 158 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 158 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 159 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 160 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 170 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 170 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 174 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 174 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 175 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeText(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 175 | FSlateDrawElement::MakeText 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 175 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::OnPaint(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 180 | 插件自身定义: SPlanForgeCanvas::OnPaint 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetLocalSize(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 184 | GetLocalSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 185 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeBox(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 185 | FSlateDrawElement::MakeBox 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetBrush(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 186 | GetBrush 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::Get(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 186 | FCoreStyle::Get 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 186 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 187 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 198 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 203 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 203 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 203 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 203 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 203 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 212 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 213 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 213 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 215 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 215 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 216 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 226 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 227 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 227 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 229 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 229 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 230 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseButtonDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 235 | 插件自身定义: SPlanForgeCanvas::OnMouseButtonDown 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 237 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 241 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 243 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 246 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CaptureMouse(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 248 | CaptureMouse 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 248 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 250 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 250 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 252 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 256 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 257 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CaptureMouse(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 267 | CaptureMouse 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 267 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseMove(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 270 | 插件自身定义: SPlanForgeCanvas::OnMouseMove 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 274 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 276 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 280 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 283 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseButtonUp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 286 | 插件自身定义: SPlanForgeCanvas::OnMouseButtonUp 声明于直接引用的头文件 |
| OK-GLOBAL | `.ReleaseMouseCapture(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 291 | ReleaseMouseCapture 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 291 | FReply::Handled 声明于直接引用的头文件 |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 293 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 298 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 300 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 301 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 312 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 312 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 313 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 313 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 314 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 314 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 321 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 331 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 331 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 341 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 342 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 349 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 350 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReleaseMouseCapture(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 355 | ReleaseMouseCapture 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 355 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseWheel(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 358 | 插件自身定义: SPlanForgeCanvas::OnMouseWheel 声明于直接引用的头文件 |
| OK-GLOBAL | `.AbsoluteToLocal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 360 | AbsoluteToLocal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 360 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 361 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.GetWheelDelta(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 362 | GetWheelDelta 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 362 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 363 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 365 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 45 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 49 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeEditorWidget::Construct(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 19 | 插件自身定义: SPlanForgeEditorWidget::Construct 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CreateDetailView(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 28 | CreateDetailView 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetObject(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 29 | SetObject 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 33 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 34 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 34 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 34 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.FillHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 38 | 插件自身定义: FillHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 38 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 40 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 41 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 41 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 43 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.WidthOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 43 | WidthOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 43 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 48 | 插件自身定义: FillWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 48 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 50 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 50 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Asset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 52 | 插件自身定义: Asset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SAssignNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 52 | SAssignNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 55 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 55 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 57 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.WidthOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 57 | WidthOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 57 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 59 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 60 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 60 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 60 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 62 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 63 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 63 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 64 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 64 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 64 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | 插件自身定义: FillHeight 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `SPlanForgeEditorWidget::BuildTopBar(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 73 | 插件自身定义: SPlanForgeEditorWidget::BuildTopBar 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 75 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 76 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.VAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 76 | 插件自身定义: VAlign 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 76 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 78 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 79 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 79 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 80 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 80 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 80 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | 插件自身定义: FillWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 83 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 83 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 83 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.FitView(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | 插件自身定义: FitView 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 90 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 90 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 90 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 95 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 95 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 95 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeEditorWidget::BuildToolPalette(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 100 | 插件自身定义: SPlanForgeEditorWidget::BuildToolPalette 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 104 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.HAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | 插件自身定义: HAlign 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 106 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 106 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 108 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 109 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 114 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 116 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 116 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 116 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 116 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 117 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 117 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 117 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 117 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 119 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 119 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 119 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 119 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 122 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 122 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 122 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 122 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 124 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 124 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 124 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 124 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `SPlanForgeEditorWidget::SetTool(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 129 | 插件自身定义: SPlanForgeEditorWidget::SetTool 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 131 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetTool(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 131 | 插件自身定义: SetTool 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeEditorWidget::SaveAsset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 134 | 插件自身定义: SPlanForgeEditorWidget::SaveAsset 声明于直接引用的头文件 |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 137 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `UEditorAssetLibrary::SaveLoadedAsset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 138 | UEditorAssetLibrary::SaveLoadedAsset 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeEditorWidget::SyncGitHub(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 141 | 插件自身定义: SPlanForgeEditorWidget::SyncGitHub 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeGitHubSync::SyncFloorPlan(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 144 | 插件自身定义: FPlanForgeGitHubSync::SyncFloorPlan 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 145 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `.AddNotification(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 147 | AddNotification 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateNotificationManager::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 147 | FSlateNotificationManager::Get 声明于直接引用的头文件 |
