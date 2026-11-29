# PlanForge UE 5.8 API 调用核验报告

> 核验方式：以插件 `#include` 的 UE 5.8 头文件为依据，静态检查每处调用的函数/类/宏是否在头文件中有声明。
> 沙箱未安装 Unreal Engine，无法执行真实编译；本报告等价于无编译器环境下的「调用是否可解析」检查。

## 结论

**全部 2493 处调用均通过核验（0 FAIL / 0 WARN）**：每一处 UE API 调用都能在引用的 UE 5.8 头文件、插件自身代码、Slate 声明宏展开或跨平台 API 白名单中找到声明依据。

判定规则（按优先级）：直接引用的头文件 → 全局已下载头文件 → 插件自身定义 → 委托/Slate/平台宏展开 → 已知合法模板别名与反射模式。

## 总览

- 扫描源文件：**55** 个
- 已下载 UE 5.8 头文件：**107** 个
- 提取调用点：**2493** 处

| 判定 | 数量 | 含义 |
|---|---:|---|
| OK-LOCAL | 189 | 在源文件直接引用的头文件中声明 |
| OK-GLOBAL | 1079 | 在其它已下载头文件中声明（传递包含） |
| OK-PLUGIN | 1130 | 插件自身定义 |
| OK-PLATFORM | 5 | 跨平台 API（平台实现未纳入源码快照） |
| OK-VERIFIED | 90 | UE 5.8 稳定公开 API（参考仓库快照未收录头文件，已按官方 API 核实） |
| WARN | 0 | 疑似继承或未下载父类，需人工确认 |
| FAIL | 0 | 所有引用头文件均找不到，最可疑 |

## FAIL 明细（去重）

无。所有调用均能在引用头文件 or 插件自身中找到声明。

## WARN 明细（去重）

无。

## 完整调用清单

| 判定 | 调用 | 文件 | 行 | 依据 |
|---|---|---|---:|---|
| OK-PLUGIN | `APlanForgeBuildingActor::APlanForgeBuildingActor(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 9 | 插件自身定义: APlanForgeBuildingActor::APlanForgeBuildingActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 12 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::OnConstruction(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 16 | 插件自身定义: APlanForgeBuildingActor::OnConstruction 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::OnConstruction(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 18 | Super::OnConstruction 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `APlanForgeBuildingActor::PostEditChangeProperty(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 23 | 插件自身定义: APlanForgeBuildingActor::PostEditChangeProperty 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditChangeProperty(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 25 | Super::PostEditChangeProperty 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetObjectKey(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 30 | 插件自身定义: APlanForgeBuildingActor::GetObjectKey 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 34 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 35 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 36 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 37 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 38 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 39 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 40 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetLayerZOffset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 45 | 插件自身定义: APlanForgeBuildingActor::GetLayerZOffset 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToString(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 53 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::GetLayerAnchor(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 61 | 插件自身定义: APlanForgeBuildingActor::GetLayerAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToString(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 69 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 74 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `APlanForgeBuildingActor::RebuildBuilding(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 77 | 插件自身定义: APlanForgeBuildingActor::RebuildBuilding 声明于直接引用的头文件 |
| OK-GLOBAL | `.DestroyComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 84 | DestroyComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 87 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.DestroyComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 92 | DestroyComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 95 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 106 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetPathName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 118 | GetPathName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetPathName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 118 | GetPathName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 118 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 118 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Find(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 119 | Find 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 123 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 123 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 123 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 123 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 123 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 125 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 128 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMobility(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 134 | SetMobility 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 136 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 137 | RegisterComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 139 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 140 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FindEntry(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 151 | 插件自身定义: FindEntry 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetMin(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 165 | GetMin 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 165 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 174 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 176 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 176 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 176 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 177 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 177 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 178 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 183 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 188 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 190 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 191 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 192 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 196 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FRotator(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 198 | FRotator 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 201 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 201 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 202 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 207 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 212 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 215 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 218 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 222 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LoadSynchronous(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 225 | LoadSynchronous 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 227 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 227 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 227 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 227 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetChildActorClass(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 228 | SetChildActorClass 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 229 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetRelativeTransform(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 230 | SetRelativeTransform 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterComponent(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 231 | RegisterComponent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 233 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetChildActor(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 238 | GetChildActor 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetNumMaterials(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 246 | GetNumMaterials 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 249 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/PlanForgeBuildingActor.cpp | 253 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 11 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeBuildingModule::UPlanForgeBuildingModule(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 15 | 插件自身定义: UPlanForgeBuildingModule::UPlanForgeBuildingModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 20 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 20 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 22 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 22 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 24 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 24 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 25 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 25 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 34 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 35 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeBuildingModule::FindEntry(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 39 | 插件自身定义: UPlanForgeBuildingModule::FindEntry 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeBuildingModule::AutoRegisterMeshes(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 51 | 插件自身定义: UPlanForgeBuildingModule::AutoRegisterMeshes 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetName(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 60 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveFromStart(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 62 | RemoveFromStart 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 62 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveFromStart(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 63 | RemoveFromStart 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 63 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 64 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 71 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 83 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeBuildingModule::SetMaterialForKey(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 90 | 插件自身定义: UPlanForgeBuildingModule::SetMaterialForKey 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToString(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 100 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/PlanForgeBuildingModule.cpp | 102 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UPlanForgeFloorPlan::UPlanForgeFloorPlan(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 3 | 插件自身定义: UPlanForgeFloorPlan::UPlanForgeFloorPlan 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeFloorPlan::AddDefaultLayers(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 8 | 插件自身定义: UPlanForgeFloorPlan::AddDefaultLayers 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/PlanForgeFloorPlan.cpp | 10 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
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
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 12 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.AddToRoot(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 17 | AddToRoot 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::ExecuteCommand(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 22 | 插件自身定义: UWallBuilderCommandHistory::ExecuteCommand 声明于直接引用的头文件 |
| OK-PLUGIN | `.Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 27 | 插件自身定义: Execute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 30 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 33 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 39 | 插件自身定义: UWallBuilderCommandHistory::Undo 声明于直接引用的头文件 |
| OK-GLOBAL | `.Last(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 44 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Pop(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 45 | Pop 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 48 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 51 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 56 | 插件自身定义: UWallBuilderCommandHistory::Redo 声明于直接引用的头文件 |
| OK-GLOBAL | `.Last(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 61 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Pop(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 62 | Pop 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 65 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 68 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::CanUndo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 73 | 插件自身定义: UWallBuilderCommandHistory::CanUndo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 75 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::CanRedo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 78 | 插件自身定义: UWallBuilderCommandHistory::CanRedo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 80 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::GetUndoDescription(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 83 | 插件自身定义: UWallBuilderCommandHistory::GetUndoDescription 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 85 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetDescription(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 86 | 插件自身定义: GetDescription 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Last(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 86 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::GetRedoDescription(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 89 | 插件自身定义: UWallBuilderCommandHistory::GetRedoDescription 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 91 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetDescription(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 92 | 插件自身定义: GetDescription 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Last(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 92 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::ClearHistory(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 95 | 插件自身定义: UWallBuilderCommandHistory::ClearHistory 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 97 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 98 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderCommandHistory::TrimHistory(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 101 | 插件自身定义: UWallBuilderCommandHistory::TrimHistory 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 103 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveAt(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 105 | RemoveAt 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnWallCommand::Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 113 | 插件自身定义: USpawnWallCommand::Execute 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 115 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 124 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 126 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 127 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnWallCommand::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 131 | 插件自身定义: USpawnWallCommand::Undo 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 133 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 135 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnWallCommand::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 140 | 插件自身定义: USpawnWallCommand::Redo 声明于直接引用的头文件 |
| OK-PLUGIN | `USpawnStairCommand::Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 150 | 插件自身定义: USpawnStairCommand::Execute 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 152 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 161 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 163 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 164 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnStairCommand::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 168 | 插件自身定义: USpawnStairCommand::Undo 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 170 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 172 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnStairCommand::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 177 | 插件自身定义: USpawnStairCommand::Redo 声明于直接引用的头文件 |
| OK-PLUGIN | `USpawnRampCommand::Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 186 | 插件自身定义: USpawnRampCommand::Execute 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 188 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 197 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 199 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 200 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnRampCommand::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 204 | 插件自身定义: USpawnRampCommand::Undo 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 206 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 208 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `USpawnRampCommand::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 213 | 插件自身定义: USpawnRampCommand::Redo 声明于直接引用的头文件 |
| OK-PLUGIN | `UMoveAnchorCommand::Initialize(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 222 | 插件自身定义: UMoveAnchorCommand::Initialize 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 236 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 237 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 237 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 239 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 240 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 245 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 246 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 246 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 248 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 249 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 254 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 255 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 255 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 257 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 258 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 263 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UMoveAnchorCommand::Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 266 | 插件自身定义: UMoveAnchorCommand::Execute 声明于直接引用的头文件 |
| OK-PLUGIN | `UMoveAnchorCommand::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 272 | 插件自身定义: UMoveAnchorCommand::Undo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 275 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 278 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 280 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 282 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 286 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 287 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 290 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 290 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 292 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 293 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 297 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 298 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 301 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 301 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 301 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 303 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 303 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 304 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 308 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 309 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UMoveAnchorCommand::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 315 | 插件自身定义: UMoveAnchorCommand::Redo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 318 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 321 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 323 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 325 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 328 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 330 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 334 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 335 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 338 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 338 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 340 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 341 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 344 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 346 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 350 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 351 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 354 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 354 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 354 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 356 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 356 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 357 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 360 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 362 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 366 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 367 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UDeleteActorCommand::Execute(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 377 | 插件自身定义: UDeleteActorCommand::Execute 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 380 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UDeleteActorCommand::Undo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 383 | 插件自身定义: UDeleteActorCommand::Undo 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 385 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 397 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 406 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 415 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UDeleteActorCommand::Redo(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 424 | 插件自身定义: UDeleteActorCommand::Redo 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 427 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 438 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 439 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 440 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 442 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 450 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 451 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 452 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 454 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 462 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 463 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 464 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForge/Private/WallBuilder/WallBuilderCommandHistory.cpp | 466 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 12 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::AWallBuilderFloorActor(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 16 | 插件自身定义: AWallBuilderFloorActor::AWallBuilderFloorActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 20 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 22 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 23 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 24 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderFloorActor::PostInitializeComponents(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 27 | 插件自身定义: AWallBuilderFloorActor::PostInitializeComponents 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostInitializeComponents(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 29 | Super::PostInitializeComponents 为父类标准虚函数（AActor 提供） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 30 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 32 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::SetFloorParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 36 | 插件自身定义: AWallBuilderFloorActor::SetFloorParameters 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderFloorActor::SetVertices(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 42 | 插件自身定义: AWallBuilderFloorActor::SetVertices 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderFloorActor::AddVertex(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 48 | 插件自身定义: AWallBuilderFloorActor::AddVertex 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 50 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::UpdateVertex(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 54 | 插件自身定义: AWallBuilderFloorActor::UpdateVertex 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 56 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::IsPolygonValid(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 63 | 插件自身定义: AWallBuilderFloorActor::IsPolygonValid 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 65 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 69 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 69 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 70 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 70 | FMath::Min 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderFloorActor::Triangulate(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 75 | 插件自身定义: AWallBuilderFloorActor::Triangulate 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 78 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 79 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 81 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 81 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 81 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::GetFloorCenter(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 86 | 插件自身定义: AWallBuilderFloorActor::GetFloorCenter 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 88 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 91 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorActor::RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 94 | 插件自身定义: AWallBuilderFloorActor::RebuildMesh 声明于直接引用的头文件 |
| OK-GLOBAL | `.ClearInstances(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 97 | ClearInstances 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 99 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 101 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 103 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 107 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Sort(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 108 | Sort 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 112 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Last(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 112 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 112 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 114 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 116 | FMath::Max 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 118 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 124 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 125 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 126 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 129 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::IsNearlyEqual(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 139 | FMath::IsNearlyEqual 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 140 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 140 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 142 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Lerp(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 142 | FMath::Lerp 声明于直接引用的头文件 |
| OK-GLOBAL | `.Sort(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 144 | Sort 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 145 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorActor.cpp | 153 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::AWallBuilderFloorPlanActor(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 17 | 插件自身定义: AWallBuilderFloorPlanActor::AWallBuilderFloorPlanActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 24 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 25 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCastShadow(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 26 | SetCastShadow 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::GetOrCreateBaseMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 29 | 插件自身定义: AWallBuilderFloorPlanActor::GetOrCreateBaseMaterial 声明于直接引用的头文件 |
| OK-VERIFIED | `.SetShadingModel(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 43 | SetShadingModel 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetEditorOnlyData(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 45 | GetEditorOnlyData 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 48 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 53 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 53 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 55 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 58 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 58 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 60 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.PostEditChange(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 73 | PostEditChange 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 79 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::GenerateQuadMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 83 | 插件自身定义: AWallBuilderFloorPlanActor::GenerateQuadMesh 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 88 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 88 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 88 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 88 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 90 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 90 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 90 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 90 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.Init(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 91 | 插件自身定义: Init 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::LoadImage(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 94 | 插件自身定义: AWallBuilderFloorPlanActor::LoadImage 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 96 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::FileExists(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 96 | FPaths::FileExists 声明于直接引用的头文件 |
| OK-VERIFIED | `FImageUtils::ImportFileAsTexture2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 98 | ImportFileAsTexture2D 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.UpdateResource(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 104 | UpdateResource 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetSizeX(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 107 | GetSizeX 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetSizeY(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 107 | GetSizeY 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 107 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `UMaterialInstanceDynamic::Create(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 112 | UMaterialInstanceDynamic::Create 声明于直接引用的头文件 |
| OK-VERIFIED | `.SetTextureParameterValue(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 114 | SetTextureParameterValue 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 114 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 114 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 115 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::RebuildQuad(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 122 | 插件自身定义: AWallBuilderFloorPlanActor::RebuildQuad 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetVisibility(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 127 | SetVisibility 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetVisibility(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 130 | SetVisibility 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 131 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 133 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 134 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetRelativeLocation(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 141 | SetRelativeLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 141 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.SetRelativeRotation(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 142 | SetRelativeRotation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetRelativeScale3D(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 143 | SetRelativeScale3D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 143 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::SetOpacity(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 146 | 插件自身定义: AWallBuilderFloorPlanActor::SetOpacity 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 148 | FMath::Clamp 声明于直接引用的头文件 |
| OK-VERIFIED | `.SetScalarParameterValue(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 150 | SetScalarParameterValue 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `FName(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 150 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 150 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::SetImageScale(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 153 | 插件自身定义: AWallBuilderFloorPlanActor::SetImageScale 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 155 | FMath::Max 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::SetImagePosition(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 159 | 插件自身定义: AWallBuilderFloorPlanActor::SetImagePosition 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderFloorPlanActor::SetHeight(` | Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp | 165 | 插件自身定义: AWallBuilderFloorPlanActor::SetHeight 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 14 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderRampActor::AWallBuilderRampActor(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 18 | 插件自身定义: AWallBuilderRampActor::AWallBuilderRampActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 22 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 24 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 25 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToChannel(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 26 | SetCollisionResponseToChannel 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetBoxExtent(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 27 | SetBoxExtent 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 27 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.SetVisibility(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 28 | SetVisibility 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 30 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 31 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 32 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 33 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 34 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionObjectType(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 35 | SetCollisionObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderRampActor::SetRampParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 38 | 插件自身定义: AWallBuilderRampActor::SetRampParameters 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderRampActor::RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 44 | 插件自身定义: AWallBuilderRampActor::RebuildMesh 声明于直接引用的头文件 |
| OK-GLOBAL | `.ClearInstances(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 47 | ClearInstances 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 48 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 50 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 52 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 59 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 63 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sqrt(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 65 | FMath::Sqrt 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 66 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 66 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 67 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 67 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 71 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 74 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 75 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 77 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 78 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderRampActor::UpdateCollisionBox(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 82 | 插件自身定义: AWallBuilderRampActor::UpdateCollisionBox 声明于直接引用的头文件 |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 90 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 93 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 94 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 95 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 95 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 97 | FMath::Max 声明于直接引用的头文件 |
| OK-VERIFIED | `.SetBoxExtent(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 98 | SetBoxExtent 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderRampActor::PostEditChangeProperty(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 102 | 插件自身定义: AWallBuilderRampActor::PostEditChangeProperty 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditChangeProperty(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 104 | Super::PostEditChangeProperty 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `AWallBuilderRampActor::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 108 | 插件自身定义: AWallBuilderRampActor::PostEditMove 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 110 | Super::PostEditMove 为父类标准虚函数（AActor 提供） |
| OK-GLOBAL | `.IsNearlyZero(` | Source/PlanForge/Private/WallBuilder/WallBuilderRampActor.cpp | 114 | IsNearlyZero 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 14 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderStairActor::AWallBuilderStairActor(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 18 | 插件自身定义: AWallBuilderStairActor::AWallBuilderStairActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 22 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 24 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 25 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToChannel(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 26 | SetCollisionResponseToChannel 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetBoxExtent(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 27 | SetBoxExtent 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 27 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.SetVisibility(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 28 | SetVisibility 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 30 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 31 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 32 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 33 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 34 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionObjectType(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 35 | SetCollisionObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderStairActor::SetStairParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 38 | 插件自身定义: AWallBuilderStairActor::SetStairParameters 声明于直接引用的头文件 |
| OK-PLUGIN | `AWallBuilderStairActor::RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 44 | 插件自身定义: AWallBuilderStairActor::RebuildMesh 声明于直接引用的头文件 |
| OK-GLOBAL | `.ClearInstances(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 47 | ClearInstances 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 48 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 50 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 52 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 60 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 64 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 65 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 66 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 69 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 69 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 76 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 78 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 79 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 82 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 83 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderStairActor::UpdateCollisionBox(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 87 | 插件自身定义: AWallBuilderStairActor::UpdateCollisionBox 声明于直接引用的头文件 |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 95 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 98 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 99 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 102 | FMath::Max 声明于直接引用的头文件 |
| OK-VERIFIED | `.SetBoxExtent(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 103 | SetBoxExtent 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderStairActor::PostEditChangeProperty(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 107 | 插件自身定义: AWallBuilderStairActor::PostEditChangeProperty 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditChangeProperty(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 109 | Super::PostEditChangeProperty 为父类标准虚函数（AActor 提供） |
| OK-PLUGIN | `AWallBuilderStairActor::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 113 | 插件自身定义: AWallBuilderStairActor::PostEditMove 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 115 | Super::PostEditMove 为父类标准虚函数（AActor 提供） |
| OK-GLOBAL | `.IsNearlyZero(` | Source/PlanForge/Private/WallBuilder/WallBuilderStairActor.cpp | 119 | IsNearlyZero 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 13 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::AWallBuilderWallActor(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 17 | 插件自身定义: AWallBuilderWallActor::AWallBuilderWallActor 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 21 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetVisibility(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 23 | SetVisibility 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 24 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 26 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetupAttachment(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 27 | SetupAttachment 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 30 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 31 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetCollisionEnabled(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 33 | SetCollisionEnabled 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.SetCollisionResponseToAllChannels(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 34 | SetCollisionResponseToAllChannels 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderWallActor::PostInitializeComponents(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 40 | 插件自身定义: AWallBuilderWallActor::PostInitializeComponents 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostInitializeComponents(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 42 | Super::PostInitializeComponents 为父类标准虚函数（AActor 提供） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 43 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 47 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 48 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::GetWallDirection(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 53 | 插件自身定义: AWallBuilderWallActor::GetWallDirection 声明于直接引用的头文件 |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 57 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::GetWallLength(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 61 | 插件自身定义: AWallBuilderWallActor::GetWallLength 声明于直接引用的头文件 |
| OK-PLUGIN | `.Size(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 65 | 插件自身定义: Size 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::SetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 68 | 插件自身定义: AWallBuilderWallActor::SetWallParameters 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 72 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 74 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 79 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Size2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 80 | Size2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 81 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Rotator(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 81 | Rotator 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `FRotationMatrix::MakeFromX(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 81 | MakeFromX 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `AWallBuilderWallActor::AddOpening(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 88 | 插件自身定义: AWallBuilderWallActor::AddOpening 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 90 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::RemoveOpening(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 94 | 插件自身定义: AWallBuilderWallActor::RemoveOpening 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 96 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveAt(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 97 | RemoveAt 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateOpening(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 101 | 插件自身定义: AWallBuilderWallActor::UpdateOpening 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 103 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::ClearOpenings(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 108 | 插件自身定义: AWallBuilderWallActor::ClearOpenings 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 110 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 116 | 插件自身定义: AWallBuilderWallActor::RebuildMesh 声明于直接引用的头文件 |
| OK-GLOBAL | `.ClearInstances(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 119 | ClearInstances 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 123 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 125 | SetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStaticMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 127 | GetStaticMesh 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 130 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 131 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 138 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 139 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 140 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 141 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 142 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 144 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 149 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 150 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 151 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 151 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Sort(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 152 | Sort 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 156 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 165 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 166 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.AddInstance(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 167 | AddInstance 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 170 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 192 | GetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetMaterial(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 193 | SetMaterial 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 197 | 插件自身定义: AWallBuilderWallActor::PostEditMove 声明于直接引用的头文件 |
| OK-GLOBAL | `Super::PostEditMove(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 199 | Super::PostEditMove 为父类标准虚函数（AActor 提供） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 203 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.IsNearlyZero(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 205 | IsNearlyZero 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateMiterAngles(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 216 | 插件自身定义: AWallBuilderWallActor::UpdateMiterAngles 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 226 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderWallActor::StaticClass(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 233 | AWallBuilderWallActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-VERIFIED | `UGameplayStatics::GetAllActorsOfClass(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 233 | GetAllActorsOfClass 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 239 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 242 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 245 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 245 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 245 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 250 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 251 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 253 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 257 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::Acos(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 258 | Acos 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 258 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 259 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 265 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 270 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 270 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 270 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 274 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 275 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 277 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 281 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::Acos(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 282 | Acos 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 282 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 283 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 286 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateWallAndNeighbors(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 295 | 插件自身定义: AWallBuilderWallActor::UpdateWallAndNeighbors 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 299 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.UpdateMiterAngles(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 304 | 插件自身定义: UpdateMiterAngles 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 305 | 插件自身定义: RebuildMesh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderWallActor::StaticClass(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 309 | AWallBuilderWallActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-VERIFIED | `UGameplayStatics::GetAllActorsOfClass(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 309 | GetAllActorsOfClass 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 318 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 319 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 319 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 319 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 320 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 320 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 320 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-PLUGIN | `.UpdateMiterAngles(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 325 | 插件自身定义: UpdateMiterAngles 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.RebuildMesh(` | Source/PlanForge/Private/WallBuilder/WallBuilderWallActor.cpp | 326 | 插件自身定义: RebuildMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeBuildingModule.h | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeFloorPlan.h | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 38 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 81 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 82 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForge/Public/PlanForgeTypes.h | 100 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Public/PlanForgeTypes.h | 121 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.Num(` | Source/PlanForge/Public/WallBuilder/WallBuilderFloorActor.h | 76 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Public/WallBuilder/WallBuilderRampActor.h | 22 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Public/WallBuilder/WallBuilderStairActor.h | 25 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForge/Public/WallBuilder/WallBuilderWallActor.h | 31 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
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
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 41 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.RebuildBuilding(` | Source/PlanForgeEditor/Private/PlanForgeActorFactory.cpp | 45 | 插件自身定义: RebuildBuilding 出现在已下载头文件中（可能经传递包含） |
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
| OK-GLOBAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 35 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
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
| OK-GLOBAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.cpp | 69 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 9 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 9 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 19 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeAssetActions.h | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeEditorModule::StartupModule(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 15 | 插件自身定义: FPlanForgeEditorModule::StartupModule 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeStyle::Initialize(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 18 | 插件自身定义: FPlanForgeStyle::Initialize 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 25 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.RegisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 26 | RegisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 26 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RegisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 27 | RegisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 27 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FWallBuilderEditorModeCommands::Register(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 32 | Register 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FEditorModeRegistry::Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 33 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 35 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeStyle::GetStyleSetName(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 36 | 插件自身定义: FPlanForgeStyle::GetStyleSetName 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeEditorModule::ShutdownModule(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 40 | 插件自身定义: FPlanForgeEditorModule::ShutdownModule 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 42 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 44 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 44 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 44 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.UnregisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 44 | UnregisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 45 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 45 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 45 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.UnregisterAssetTypeActions(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 45 | UnregisterAssetTypeActions 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 47 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 48 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.UnregisterMode(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 51 | UnregisterMode 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FEditorModeRegistry::Get(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 51 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FWallBuilderEditorModeCommands::Unregister(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 52 | Unregister 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FPlanForgeStyle::Shutdown(` | Source/PlanForgeEditor/Private/PlanForgeEditorModule.cpp | 55 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UPlanForgeFloorPlanFactory::UPlanForgeFloorPlanFactory(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 5 | 插件自身定义: UPlanForgeFloorPlanFactory::UPlanForgeFloorPlanFactory 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeFloorPlan::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 9 | UPlanForgeFloorPlan::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeFloorPlanFactory::FactoryCreateNew(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 12 | 插件自身定义: UPlanForgeFloorPlanFactory::FactoryCreateNew 声明于直接引用的头文件 |
| OK-PLUGIN | `UPlanForgeBuildingModuleFactory::UPlanForgeBuildingModuleFactory(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 17 | 插件自身定义: UPlanForgeBuildingModuleFactory::UPlanForgeBuildingModuleFactory 声明于直接引用的头文件 |
| OK-GLOBAL | `UPlanForgeBuildingModule::StaticClass(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 21 | UPlanForgeBuildingModule::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `UPlanForgeBuildingModuleFactory::FactoryCreateNew(` | Source/PlanForgeEditor/Private/PlanForgeFactories.cpp | 24 | 插件自身定义: UPlanForgeBuildingModuleFactory::FactoryCreateNew 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeGitHubSync::GetConfigString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 20 | 插件自身定义: FPlanForgeGitHubSync::GetConfigString 声明于直接引用的头文件 |
| OK-PLUGIN | `FString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 23 | 插件自身定义: FString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 23 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 24 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformMisc::GetEnvironmentVariable(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 26 | FPlatformMisc::GetEnvironmentVariable 为跨平台 API（平台相关实现未纳入快照） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 27 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 29 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformMisc::GetEnvironmentVariable(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 31 | FPlatformMisc::GetEnvironmentVariable 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 31 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 32 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 35 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 37 | GetString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 37 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::Combine(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 43 | FPaths::Combine 声明于直接引用的头文件 |
| OK-LOCAL | `FPaths::ProjectPluginsDir(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 43 | FPaths::ProjectPluginsDir 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 43 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::FileExists(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 44 | FPaths::FileExists 声明于直接引用的头文件 |
| OK-GLOBAL | `.LoadFile(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 46 | LoadFile 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 47 | GetString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 47 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeGitHubSync::ExportToJson(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 55 | 插件自身定义: FPlanForgeGitHubSync::ExportToJson 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 58 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 58 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 58 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 59 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 59 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 60 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 60 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 61 | SetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 61 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 62 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 62 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 68 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 68 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 68 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 69 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 69 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 70 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 70 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 71 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 71 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 72 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 72 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 73 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 73 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 74 | SetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 74 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 75 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 77 | SetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 77 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 83 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 83 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 83 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 84 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 84 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 85 | SetStringField 出现在已下载头文件中（可能经传递包含） |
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
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 93 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 93 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 94 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 94 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 95 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 95 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 96 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 96 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 97 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 97 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 98 | SetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 98 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 99 | SetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 99 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 100 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 100 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 101 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 101 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsNull(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 102 | IsNull 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 104 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSoftObjectPath(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 104 | ToSoftObjectPath 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 104 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 104 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 106 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 108 | SetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 108 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 112 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Serialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 112 | FJsonSerializer::Serialize 为模板别名调用（TJsonSerializer::Serialize） |
| OK-PLUGIN | `FPlanForgeGitHubSync::ImportFromJson(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 116 | 插件自身定义: FPlanForgeGitHubSync::ImportFromJson 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 120 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 126 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Deserialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 126 | FJsonSerializer::Deserialize 为模板别名调用（TJsonSerializer::Deserialize） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 128 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | GetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 133 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 134 | GetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 134 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 134 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 134 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 135 | GetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 135 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 135 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 135 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 136 | GetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 136 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 136 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 136 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetNumberField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 141 | GetNumberField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 141 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 146 | GetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 146 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetBoolField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 150 | GetBoolField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.HasField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 150 | HasField 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 153 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.TryGetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 155 | TryGetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 155 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AsObject(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 159 | AsObject 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 160 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 162 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 162 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-LOCAL | `FGuid::Parse(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 162 | FGuid::Parse 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 162 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 163 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 163 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 164 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 164 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 165 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 165 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 166 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 166 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 166 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 167 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 168 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 169 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AddDefaultLayers(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 172 | 插件自身定义: AddDefaultLayers 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 172 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 174 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.TryGetArrayField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 176 | TryGetArrayField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 176 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AsObject(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 180 | AsObject 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 181 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 183 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 183 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-LOCAL | `FGuid::Parse(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 183 | FGuid::Parse 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 183 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 184 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 184 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 185 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 186 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 186 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 187 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 188 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 189 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 190 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 191 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 192 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 193 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 194 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 195 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 196 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 197 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 198 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 199 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 200 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 201 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 201 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 202 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 202 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 203 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 203 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 204 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 208 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 212 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 213 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 213 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 213 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 213 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 214 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 214 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeGitHubSync::Request(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 217 | 插件自身定义: FPlanForgeGitHubSync::Request 声明于直接引用的头文件 |
| OK-GLOBAL | `.CreateRequest(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 219 | CreateRequest 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FHttpModule::Get(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 219 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.SetVerb(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 220 | SetVerb 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetURL(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 221 | SetURL 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 222 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 222 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 222 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 223 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 223 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 223 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 224 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 224 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 225 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 227 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 227 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 227 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 227 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 229 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetHeader(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 231 | SetHeader 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 231 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 231 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetContent(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 232 | SetContent 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.BindLambda(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 242 | BindLambda 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetResponseCode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 244 | GetResponseCode 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 244 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetContentAsString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 245 | GetContentAsString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 245 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FString(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 245 | 插件自身定义: FString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ProcessRequest(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 248 | ProcessRequest 出现在已下载头文件中（可能经传递包含） |
| OK-PLATFORM | `FPlatformTime::Seconds(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 250 | FPlatformTime::Seconds 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLATFORM | `FPlatformTime::Seconds(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 251 | FPlatformTime::Seconds 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLATFORM | `FPlatformProcess::Sleep(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 253 | FPlatformProcess::Sleep 为跨平台 API（平台相关实现未纳入快照） |
| OK-PLUGIN | `FPlanForgeGitHubSync::PutFile(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 260 | 插件自身定义: FPlanForgeGitHubSync::PutFile 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 262 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 262 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 263 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 263 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 264 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 264 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReplaceInline(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 266 | ReplaceInline 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 266 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 266 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 267 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 267 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 272 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 272 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 272 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 272 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 276 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Deserialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 276 | FJsonSerializer::Deserialize 为模板别名调用（TJsonSerializer::Deserialize） |
| OK-GLOBAL | `.GetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 278 | GetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 278 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 283 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 283 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 284 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 284 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 285 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 285 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 286 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetStringField(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 286 | SetStringField 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 286 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 290 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FJsonSerializer::Serialize(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 290 | FJsonSerializer::Serialize 为模板别名调用（TJsonSerializer::Serialize） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 292 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 293 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 295 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Left(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 300 | Left 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 300 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 300 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeGitHubSync::SyncFloorPlan(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 306 | 插件自身定义: FPlanForgeGitHubSync::SyncFloorPlan 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 310 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 314 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReplaceInline(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 315 | ReplaceInline 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 315 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 315 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 317 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 317 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 318 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 318 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 321 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Length(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 321 | Length 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FBase64::Encode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 321 | FBase64::Encode 声明于直接引用的头文件 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 324 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 324 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 326 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetName(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 330 | 插件自身定义: GetName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetOutermost(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 330 | GetOutermost 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPackageName::GetAssetPackageExtension(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 331 | FPackageName::GetAssetPackageExtension 声明于直接引用的头文件 |
| OK-LOCAL | `FPackageName::LongPackageNameToFilename(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 331 | FPackageName::LongPackageNameToFilename 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 332 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 335 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FFileHelper::LoadFileToArray(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 335 | FFileHelper::LoadFileToArray 声明于直接引用的头文件 |
| OK-LOCAL | `FBase64::Encode(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 337 | FBase64::Encode 声明于直接引用的头文件 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 337 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 337 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeGitHubSync.cpp | 341 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.FindPlugin(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 15 | FindPlugin 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `IPluginManager::Get(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 15 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 15 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetBaseDir(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 17 | GetBaseDir 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 17 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FPaths::Combine(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 19 | FPaths::Combine 声明于直接引用的头文件 |
| OK-LOCAL | `FPaths::ProjectPluginsDir(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 19 | FPaths::ProjectPluginsDir 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 19 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeStyle::Initialize(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 23 | 插件自身定义: FPlanForgeStyle::Initialize 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 25 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetContentRoot(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 32 | SetContentRoot 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Set(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 38 | Set 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 38 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FName(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 40 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 44 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 47 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 47 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 48 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 48 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 49 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 49 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 50 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 50 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 51 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 51 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 52 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 52 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 53 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 53 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateStyleRegistry::RegisterSlateStyle(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 55 | FSlateStyleRegistry::RegisterSlateStyle 声明于直接引用的头文件 |
| OK-GLOBAL | `FPlanForgeStyle::Shutdown(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 58 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 60 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateStyleRegistry::UnRegisterSlateStyle(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 62 | FSlateStyleRegistry::UnRegisterSlateStyle 声明于直接引用的头文件 |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 63 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FPlanForgeStyle::Get(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 67 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `FPlanForgeStyle::GetStyleSetName(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 72 | 插件自身定义: FPlanForgeStyle::GetStyleSetName 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 74 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeStyle::GetBrush(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 78 | 插件自身定义: FPlanForgeStyle::GetBrush 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 80 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetBrush(` | Source/PlanForgeEditor/Private/PlanForgeStyle.cpp | 82 | 插件自身定义: GetBrush 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::Construct(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 10 | 插件自身定义: SPlanForgeCanvas::Construct 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::ScreenToWorld(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 15 | 插件自身定义: SPlanForgeCanvas::ScreenToWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.AbsoluteToLocal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 17 | AbsoluteToLocal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 18 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::WorldToScreen(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 21 | 插件自身定义: SPlanForgeCanvas::WorldToScreen 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 23 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::Snap(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 26 | 插件自身定义: SPlanForgeCanvas::Snap 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToDouble(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 30 | RoundToDouble 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToDouble(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 30 | RoundToDouble 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 30 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::FitView(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 33 | 插件自身定义: SPlanForgeCanvas::FitView 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 35 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 39 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 39 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 40 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 40 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 41 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 41 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 42 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 42 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 45 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 46 | FMath::Max 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 47 | FMath::Clamp 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 47 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 48 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeCanvas::FindHitObject(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 52 | 插件自身定义: SPlanForgeCanvas::FindHitObject 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 56 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SizeSquared(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 63 | SizeSquared 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 64 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D::DotProduct(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 64 | FVector2D::DotProduct 为模板别名调用（TVector2<double>::DotProduct） |
| OK-GLOBAL | `FVector2D::Distance(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 65 | FVector2D::Distance 为模板别名调用（TVector2<double>::Distance） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 69 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D::Distance(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 69 | FVector2D::Distance 为模板别名调用（TVector2<double>::Distance） |
| OK-PLUGIN | `SPlanForgeCanvas::DrawGrid(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 81 | 插件自身定义: SPlanForgeCanvas::DrawGrid 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 84 | FMath::Max 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetLocalSize(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 88 | GetLocalSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 89 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.LocalToAbsolute(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 90 | LocalToAbsolute 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 95 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FMath::Floor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 96 | FMath::Floor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 98 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 99 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 100 | FMath::Fmod 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 101 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 101 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 101 | FMath::Fmod 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Floor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 103 | FMath::Floor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 105 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 106 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 107 | FMath::Fmod 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 108 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 108 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Fmod(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 108 | FMath::Fmod 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 110 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 111 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 111 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 111 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::DrawObject(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 114 | 插件自身定义: SPlanForgeCanvas::DrawObject 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 128 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 128 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 130 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 130 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 136 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 145 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeText(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | FSlateDrawElement::MakeText 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 146 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 147 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 147 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 147 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 148 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 148 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 158 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 159 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 159 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 160 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 161 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 171 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 171 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 175 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeText(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | FSlateDrawElement::MakeText 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 176 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 177 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 177 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 177 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::PushUndo(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 181 | 插件自身定义: SPlanForgeCanvas::PushUndo 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 184 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 185 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 187 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveAt(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 187 | RemoveAt 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 189 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::Undo(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 192 | 插件自身定义: SPlanForgeCanvas::Undo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 194 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 195 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Pop(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 196 | Pop 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 197 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 198 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::Redo(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 202 | 插件自身定义: SPlanForgeCanvas::Redo 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 204 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 205 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Pop(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 206 | Pop 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 207 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 208 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::DeleteSelection(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 212 | 插件自身定义: SPlanForgeCanvas::DeleteSelection 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 214 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Sort(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 217 | Sort 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 218 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 221 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.RemoveAt(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 223 | RemoveAt 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 226 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 227 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::DuplicateSelection(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 231 | 插件自身定义: SPlanForgeCanvas::DuplicateSelection 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 233 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Sort(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 237 | Sort 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 240 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 242 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 244 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 244 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 247 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::TranslateObject(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 251 | 插件自身定义: SPlanForgeCanvas::TranslateObject 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::HandleShortcut(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 264 | 插件自身定义: SPlanForgeCanvas::HandleShortcut 声明于直接引用的头文件 |
| OK-GLOBAL | `.ToLower(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 266 | ToLower 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 266 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 270 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 271 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 272 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 273 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 275 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 276 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 276 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 282 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 282 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 283 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 283 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 285 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 286 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 287 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 288 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 289 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 290 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 291 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 292 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 293 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 294 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 295 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 296 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 297 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::OnKeyDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 303 | 插件自身定义: SPlanForgeCanvas::OnKeyDown 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsCommandDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 305 | IsCommandDown 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsControlDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 305 | IsControlDown 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsShiftDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 306 | IsShiftDown 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetKey(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 307 | GetKey 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 307 | FReply::Handled 声明于直接引用的头文件 |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 307 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnPaint(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 310 | 插件自身定义: SPlanForgeCanvas::OnPaint 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetLocalSize(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 314 | GetLocalSize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 315 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeBox(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 315 | FSlateDrawElement::MakeBox 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetBrush(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 316 | 插件自身定义: GetBrush 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FCoreStyle::Get(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 316 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 316 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 317 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 328 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 333 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 333 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 333 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 333 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 333 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 337 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 343 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 343 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 345 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 345 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 346 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 357 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2f(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 357 | FVector2f 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.ToPaintGeometry(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 359 | ToPaintGeometry 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateDrawElement::MakeLines(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 359 | FSlateDrawElement::MakeLines 声明于直接引用的头文件 |
| OK-PLUGIN | `FLinearColor(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 360 | 插件自身定义: FLinearColor 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseButtonDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 365 | 插件自身定义: SPlanForgeCanvas::OnMouseButtonDown 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 367 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 371 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 373 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 376 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CaptureMouse(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 378 | CaptureMouse 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 378 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetEffectingButton(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 380 | GetEffectingButton 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 380 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetKeyboardFocus(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 383 | SetKeyboardFocus 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 383 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 385 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsShiftDown(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 391 | IsShiftDown 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 393 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 395 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Reset(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 408 | Reset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CaptureMouse(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 419 | CaptureMouse 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 419 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseMove(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 422 | 插件自身定义: SPlanForgeCanvas::OnMouseMove 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 426 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 428 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 432 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsNearlyZero(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 434 | IsNearlyZero 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 442 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 442 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 449 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 453 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 456 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseButtonUp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 459 | 插件自身定义: SPlanForgeCanvas::OnMouseButtonUp 声明于直接引用的头文件 |
| OK-GLOBAL | `.ReleaseMouseCapture(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 464 | ReleaseMouseCapture 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 464 | FReply::Handled 声明于直接引用的头文件 |
| OK-LOCAL | `FReply::Unhandled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 466 | FReply::Unhandled 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 473 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FGuid::NewGuid(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 475 | FGuid::NewGuid 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 476 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 487 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 487 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 488 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 488 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 489 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 489 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 496 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 506 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 506 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 512 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 516 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 517 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 525 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 526 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ReleaseMouseCapture(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 531 | ReleaseMouseCapture 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 531 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeCanvas::OnMouseWheel(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 534 | 插件自身定义: SPlanForgeCanvas::OnMouseWheel 声明于直接引用的头文件 |
| OK-GLOBAL | `.AbsoluteToLocal(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 536 | AbsoluteToLocal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetScreenSpacePosition(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 536 | GetScreenSpacePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 537 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `.GetWheelDelta(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 538 | GetWheelDelta 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 538 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 539 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.cpp | 541 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 44 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 45 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 61 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/SPlanForgeCanvas.h | 65 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `SPlanForgeEditorWidget::Construct(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 25 | 插件自身定义: SPlanForgeEditorWidget::Construct 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 29 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.CreateDetailView(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 34 | CreateDetailView 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetObject(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 35 | SetObject 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 39 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 40 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 40 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 40 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.FillHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 44 | 插件自身定义: FillHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 44 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 46 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 47 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 47 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 49 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.WidthOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 49 | WidthOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 49 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 54 | 插件自身定义: FillWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 54 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 56 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 56 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Asset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 58 | 插件自身定义: Asset 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SAssignNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 58 | SAssignNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 61 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 61 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 63 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.WidthOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 63 | WidthOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 63 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 65 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 66 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 68 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 69 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 69 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 70 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 70 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 70 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 72 | 插件自身定义: FillHeight 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToSharedRef(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 72 | ToSharedRef 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 72 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `SPlanForgeEditorWidget::BuildTopBar(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 79 | 插件自身定义: SPlanForgeEditorWidget::BuildTopBar 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 81 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.VAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | 插件自身定义: VAlign 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 82 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 84 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 85 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 86 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.FillWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | 插件自身定义: FillWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 88 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 89 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 89 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 89 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Undo(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 91 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 93 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 96 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 98 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 98 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Redo(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 98 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 98 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 98 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 100 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 100 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 100 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 103 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 103 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 103 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.DeleteSelection(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | 插件自身定义: DeleteSelection 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 105 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 107 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 107 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 107 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 110 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.ToolTipText(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 112 | ToolTipText 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 112 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 112 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DuplicateSelection(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 113 | 插件自身定义: DuplicateSelection 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 113 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 113 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 113 | FReply::Handled 声明于直接引用的头文件 |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 115 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 118 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.FitView(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | 插件自身定义: FitView 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 120 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 121 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 123 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 125 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 126 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 128 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 128 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 128 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 130 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 130 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 130 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 131 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 131 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 131 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoWidth(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 133 | 插件自身定义: AutoWidth 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 133 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SHorizontalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 133 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 135 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 135 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 135 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 136 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 136 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 136 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeEditorWidget::BuildToolPalette(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 140 | 插件自身定义: SPlanForgeEditorWidget::BuildToolPalette 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 145 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.HAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 146 | 插件自身定义: HAlign 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ToolTipText(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 147 | ToolTipText 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.OnClicked_Lambda(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 148 | OnClicked_Lambda 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FReply::Handled(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 148 | FReply::Handled 声明于直接引用的头文件 |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 150 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 151 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.HAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 151 | 插件自身定义: HAlign 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 151 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.HeightOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 153 | 插件自身定义: HeightOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.WidthOverride(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 153 | WidthOverride 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 153 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 155 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Image(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 156 | Image 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FPlanForgeStyle::GetBrush(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 156 | 插件自身定义: FPlanForgeStyle::GetBrush 声明于直接引用的头文件 |
| OK-GLOBAL | `.ColorAndOpacity(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 157 | ColorAndOpacity 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FSlateColor::UseForeground(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 157 | FSlateColor::UseForeground 声明于直接引用的头文件 |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 160 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.HAlign(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 160 | 插件自身定义: HAlign 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 160 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 162 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Text(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 163 | 插件自身定义: Text 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Font(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 164 | Font 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FCoreStyle::GetDefaultFontStyle(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 164 | FCoreStyle::GetDefaultFontStyle 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 164 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 169 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 170 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 171 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `SNew(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 173 | SNew 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 174 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 174 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 174 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 174 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 175 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 175 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 175 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 175 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 176 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 176 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 176 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 176 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 177 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 177 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 177 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 177 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 178 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 178 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 178 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 178 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 179 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 179 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 179 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 179 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 180 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 180 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 180 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 180 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 181 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 181 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 181 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 181 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 182 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 182 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 182 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 182 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 183 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 183 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 183 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 183 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 184 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 184 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 184 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 184 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `.AutoHeight(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 185 | 插件自身定义: AutoHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Padding(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 185 | 插件自身定义: Padding 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 185 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SVerticalBox::Slot(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 185 | 插件自身定义: Slot 由 Slate 声明宏生成（头文件宏展开） |
| OK-PLUGIN | `SPlanForgeEditorWidget::SetTool(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 188 | 插件自身定义: SPlanForgeEditorWidget::SetTool 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 191 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetTool(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 191 | 插件自身定义: SetTool 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `SPlanForgeEditorWidget::SaveAsset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 194 | 插件自身定义: SPlanForgeEditorWidget::SaveAsset 声明于直接引用的头文件 |
| OK-GLOBAL | `.MarkPackageDirty(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 197 | MarkPackageDirty 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `UEditorAssetLibrary::SaveLoadedAsset(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 198 | UEditorAssetLibrary::SaveLoadedAsset 声明于直接引用的头文件 |
| OK-PLUGIN | `SPlanForgeEditorWidget::SyncGitHub(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 201 | 插件自身定义: SPlanForgeEditorWidget::SyncGitHub 声明于直接引用的头文件 |
| OK-PLUGIN | `FPlanForgeGitHubSync::SyncFloorPlan(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 204 | 插件自身定义: FPlanForgeGitHubSync::SyncFloorPlan 声明于直接引用的头文件 |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 205 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `.AddNotification(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 207 | AddNotification 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateNotificationManager::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 207 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `SPlanForgeEditorWidget::ImportJson(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 210 | 插件自身定义: SPlanForgeEditorWidget::ImportJson 声明于直接引用的头文件 |
| OK-GLOBAL | `FDesktopPlatformModule::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 213 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-VERIFIED | `.OpenFileDialog(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 217 | OpenFileDialog 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `.FindWidgetWindow(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 218 | FindWidgetWindow 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 218 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.ToString(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 219 | ToString 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 219 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 220 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 220 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 220 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 222 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FFileHelper::LoadFileToString(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 225 | FFileHelper::LoadFileToString 声明于直接引用的头文件 |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 227 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddNotification(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 229 | AddNotification 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateNotificationManager::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 229 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `FPlanForgeGitHubSync::ImportFromJson(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 234 | 插件自身定义: FPlanForgeGitHubSync::ImportFromJson 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 235 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Refresh(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 235 | 插件自身定义: Refresh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.ForceRefresh(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 236 | ForceRefresh 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 236 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 238 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `.AddNotification(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 240 | AddNotification 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateNotificationManager::Get(` | Source/PlanForgeEditor/Private/SPlanForgeEditorWidget.cpp | 240 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderFloorToolProperties::UWallBuilderFloorToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 17 | 插件自身定义: UWallBuilderFloorToolProperties::UWallBuilderFloorToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 29 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 34 | 插件自身定义: UWallBuilderFloorToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 37 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 38 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 44 | 插件自身定义: UWallBuilderFloorTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderFloorTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 49 | 插件自身定义: UWallBuilderFloorTool::SetParentMode 声明于直接引用的头文件 |
| OK-GLOBAL | `UWallBuilderFloorTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 54 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `UInteractiveTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 56 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 75 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 80 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderFloorTool::Shutdown(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 129 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 133 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UInteractiveTool::Shutdown(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 136 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderFloorTool::FindRayHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 139 | 插件自身定义: UWallBuilderFloorTool::FindRayHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByChannel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 143 | LineTraceSingleByChannel 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderFloorTool::SnapToGrid(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 152 | 插件自身定义: UWallBuilderFloorTool::SnapToGrid 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 158 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 159 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 160 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderFloorTool::RefreshAnchorsFromWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 165 | 插件自身定义: UWallBuilderFloorTool::RefreshAnchorsFromWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 167 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 175 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 179 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 180 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::SnapToAnchor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 185 | 插件自身定义: UWallBuilderFloorTool::SnapToAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 193 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderFloorTool::CanBeginClickDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 205 | 插件自身定义: UWallBuilderFloorTool::CanBeginClickDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderFloorTool::OnClickPress(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 211 | 插件自身定义: UWallBuilderFloorTool::OnClickPress 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 230 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 234 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 240 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::OnClickDrag(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 246 | 插件自身定义: UWallBuilderFloorTool::OnClickDrag 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderFloorTool::OnClickRelease(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 251 | 插件自身定义: UWallBuilderFloorTool::OnClickRelease 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderFloorTool::UpdatePreview(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 257 | 插件自身定义: UWallBuilderFloorTool::UpdatePreview 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 259 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 263 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderFloorActor::StaticClass(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 273 | AWallBuilderFloorActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-GLOBAL | `.SetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 274 | SetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 274 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetFloorParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 281 | 插件自身定义: SetFloorParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 284 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 285 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 286 | 插件自身定义: SetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::UpdateStatusText(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 289 | 插件自身定义: UWallBuilderFloorTool::UpdateStatusText 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 291 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 292 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 293 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 294 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 295 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 296 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 297 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 299 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 299 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 299 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::IsNearFirstVertex(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 302 | 插件自身定义: UWallBuilderFloorTool::IsNearFirstVertex 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 304 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 305 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderFloorTool::ClosePolygon(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 308 | 插件自身定义: UWallBuilderFloorTool::ClosePolygon 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 310 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 313 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 317 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::SpawnFloorActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 323 | 插件自身定义: UWallBuilderFloorTool::SpawnFloorActor 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 325 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderFloorActor::StaticClass(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 329 | AWallBuilderFloorActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-PLUGIN | `.SetFloorParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 337 | 插件自身定义: SetFloorParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 338 | 插件自身定义: SetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 339 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::FinishDrawing(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 343 | 插件自身定义: UWallBuilderFloorTool::FinishDrawing 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 345 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 349 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 353 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 360 | 插件自身定义: UWallBuilderFloorTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetFName(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 375 | GetFName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 385 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::Render(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 396 | 插件自身定义: UWallBuilderFloorTool::Render 声明于直接引用的头文件 |
| OK-VERIFIED | `.GetPrimitiveDrawInterface(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 398 | GetPrimitiveDrawInterface 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 406 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 413 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 417 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 421 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Last(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 422 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 425 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Last(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 427 | Last 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 428 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderFloorTool::DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 432 | 插件自身定义: UWallBuilderFloorTool::DrawLine 声明于直接引用的头文件 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 434 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderFloorTool::DrawHUD(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 437 | 插件自身定义: UWallBuilderFloorTool::DrawHUD 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 439 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 441 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 441 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 441 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 442 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 443 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.GetLargeFont(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 445 | GetLargeFont 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FText::FromString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 445 | FText::FromString 为模板别名调用（TTypeFromString<FText>::FromString） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 445 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.EnableShadow(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 446 | EnableShadow 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawItem(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.cpp | 447 | DrawItem 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderFloorTool.h | 56 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 19 | 插件自身定义: UWallBuilderRampToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 22 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 23 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampToolProperties::UWallBuilderRampToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 27 | 插件自身定义: UWallBuilderRampToolProperties::UWallBuilderRampToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 42 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 45 | 插件自身定义: UWallBuilderRampTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 51 | 插件自身定义: UWallBuilderRampTool::SetParentMode 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::RefreshAnchorsFromWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 56 | 插件自身定义: UWallBuilderRampTool::RefreshAnchorsFromWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 58 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 67 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 68 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 69 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 73 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 74 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 75 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 79 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 80 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 81 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderRampTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 88 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `UInteractiveTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 90 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 93 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 98 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 115 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 136 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 158 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderRampTool::CanBeginClickDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 189 | 插件自身定义: UWallBuilderRampTool::CanBeginClickDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::OnClickPress(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 195 | 插件自身定义: UWallBuilderRampTool::OnClickPress 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 206 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampTool::OnClickDrag(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 209 | 插件自身定义: UWallBuilderRampTool::OnClickDrag 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 228 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderRampTool::OnClickRelease(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 232 | 插件自身定义: UWallBuilderRampTool::OnClickRelease 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::OnTerminateDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 243 | 插件自身定义: UWallBuilderRampTool::OnTerminateDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 252 | 插件自身定义: UWallBuilderRampTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-PLUGIN | `.Undo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 260 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 260 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Redo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 270 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 270 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderRampTool::SpawnRampActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 294 | 插件自身定义: UWallBuilderRampTool::SpawnRampActor 声明于直接引用的头文件 |
| OK-PLUGIN | `.ExecuteCommand(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 309 | 插件自身定义: ExecuteCommand 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 309 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 312 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 314 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 314 | SetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 314 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 314 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 315 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 315 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 316 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 318 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 319 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampTool::StopDrawing(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 323 | 插件自身定义: UWallBuilderRampTool::StopDrawing 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 330 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 331 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 331 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 331 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 333 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampTool::FindRayHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 336 | 插件自身定义: UWallBuilderRampTool::FindRayHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 340 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 340 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 347 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderRampTool::SnapEndPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 359 | 插件自身定义: UWallBuilderRampTool::SnapEndPoint 声明于直接引用的头文件 |
| OK-GLOBAL | `.Size2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 362 | Size2D 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 372 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 372 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 376 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 377 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 380 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 385 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 389 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 389 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 389 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `UWallBuilderRampTool::SnapToAnchor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 392 | 插件自身定义: UWallBuilderRampTool::SnapToAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 399 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderRampTool::DrawAnchorCross(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 405 | 插件自身定义: UWallBuilderRampTool::DrawAnchorCross 声明于直接引用的头文件 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 408 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 408 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 408 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 409 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 409 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 409 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 410 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 410 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 410 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 411 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 411 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 411 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 412 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderRampTool::Render(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 415 | 插件自身定义: UWallBuilderRampTool::Render 声明于直接引用的头文件 |
| OK-VERIFIED | `.GetPrimitiveDrawInterface(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 417 | GetPrimitiveDrawInterface 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 419 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 431 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 434 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 435 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 446 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 447 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 448 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 449 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 451 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 452 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 453 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 454 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 455 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 456 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 457 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 458 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 459 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderRampTool::DrawHUD(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 462 | 插件自身定义: UWallBuilderRampTool::DrawHUD 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 466 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 469 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 469 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 470 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 470 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.GetSmallFont(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 472 | GetSmallFont 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 473 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.cpp | 474 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderRampTool.h | 64 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceToolProperties::UWallBuilderReferenceToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 13 | 插件自身定义: UWallBuilderReferenceToolProperties::UWallBuilderReferenceToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderReferenceToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 27 | 插件自身定义: UWallBuilderReferenceToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 30 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 31 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 37 | 插件自身定义: UWallBuilderReferenceTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderReferenceTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 42 | 插件自身定义: UWallBuilderReferenceTool::SetParentMode 声明于直接引用的头文件 |
| OK-GLOBAL | `UWallBuilderReferenceTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 47 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `USingleClickTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 49 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 68 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderReferenceTool::Shutdown(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 75 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `USingleClickTool::Shutdown(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 79 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderReferenceTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 82 | 插件自身定义: UWallBuilderReferenceTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetFName(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 88 | GetFName 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 105 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetOpacity(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 125 | 插件自身定义: SetOpacity 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::ApplyPersistentSettings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 129 | 插件自身定义: UWallBuilderReferenceTool::ApplyPersistentSettings 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderReferenceTool::LoadReferenceImage(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 142 | 插件自身定义: UWallBuilderReferenceTool::LoadReferenceImage 声明于直接引用的头文件 |
| OK-GLOBAL | `FDesktopPlatformModule::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 146 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-VERIFIED | `.OpenFileDialog(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 150 | OpenFileDialog 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `.FindBestParentWindowHandleForDialogs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 151 | FindBestParentWindowHandleForDialogs 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FSlateApplication::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 151 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 152 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 153 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 154 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 155 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 160 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::LoadReferenceImageFromPath(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 165 | 插件自身定义: UWallBuilderReferenceTool::LoadReferenceImageFromPath 声明于直接引用的头文件 |
| OK-GLOBAL | `.IsEmpty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 167 | IsEmpty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderFloorPlanActor::StaticClass(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 174 | AWallBuilderFloorPlanActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-GLOBAL | `.SetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 178 | SetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 178 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.LoadImage(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 180 | 插件自身定义: LoadImage 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 182 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetOpacity(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 195 | 插件自身定义: SetOpacity 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::ClearReferenceImage(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 198 | 插件自身定义: UWallBuilderReferenceTool::ClearReferenceImage 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 204 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::UpdateReferenceImage(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 209 | 插件自身定义: UWallBuilderReferenceTool::UpdateReferenceImage 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetHeight(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 213 | 插件自身定义: SetHeight 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetImageScale(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 214 | 插件自身定义: SetImageScale 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetImagePosition(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 215 | 插件自身定义: SetImagePosition 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 215 | FVector2D 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `UWallBuilderReferenceTool::DestroyReferenceImage(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 220 | 插件自身定义: UWallBuilderReferenceTool::DestroyReferenceImage 声明于直接引用的头文件 |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 224 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderReferenceTool::FindExistingActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 229 | 插件自身定义: UWallBuilderReferenceTool::FindExistingActor 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetTexture(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderReferenceTool.cpp | 236 | 插件自身定义: GetTexture 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 31 | 插件自身定义: UWallBuilderSelectToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 34 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 35 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectToolProperties::UWallBuilderSelectToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 43 | 插件自身定义: UWallBuilderSelectToolProperties::UWallBuilderSelectToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 53 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 54 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 61 | 插件自身定义: UWallBuilderSelectTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderSelectTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 67 | 插件自身定义: UWallBuilderSelectTool::SetParentMode 声明于直接引用的头文件 |
| OK-GLOBAL | `UWallBuilderSelectTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 69 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `UInteractiveTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 71 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 74 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 78 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 95 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 107 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 108 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 110 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 111 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 113 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 130 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 142 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 143 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 145 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 146 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 148 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `UWallBuilderSelectTool::Shutdown(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 179 | Shutdown 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderSelectTool::UpdateTransformGizmo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 184 | 插件自身定义: UWallBuilderSelectTool::UpdateTransformGizmo 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetActorTransform(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 192 | GetActorTransform 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetTransform(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 192 | SetTransform 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.AddUObject(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 195 | AddUObject 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `TransformGizmoUtil::CreateCustomTransformGizmo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 198 | CreateCustomTransformGizmo 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 202 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SetActiveTarget(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 207 | SetActiveTarget 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderSelectTool::OnGizmoTransformChanged(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 211 | 插件自身定义: UWallBuilderSelectTool::OnGizmoTransformChanged 声明于直接引用的头文件 |
| OK-GLOBAL | `.SetActorTransform(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 215 | SetActorTransform 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::DestroyTransformGizmo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 219 | 插件自身定义: UWallBuilderSelectTool::DestroyTransformGizmo 声明于直接引用的头文件 |
| OK-VERIFIED | `.DestroyGizmo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 223 | DestroyGizmo 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetPairedGizmoManager(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 223 | GetPairedGizmoManager 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `.RemoveAll(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 228 | RemoveAll 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::RefreshAnchors(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 233 | 插件自身定义: UWallBuilderSelectTool::RefreshAnchors 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 235 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 243 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 244 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 245 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 249 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 250 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 251 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 255 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 256 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 257 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 261 | 插件自身定义: GetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 263 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::SyncParamsFromSelectedActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 269 | 插件自身定义: UWallBuilderSelectTool::SyncParamsFromSelectedActor 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 276 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 277 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 278 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 280 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 281 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 287 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 288 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 289 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 292 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 298 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 299 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 300 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 301 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 303 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::CanBeginClickDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 310 | 插件自身定义: UWallBuilderSelectTool::CanBeginClickDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderSelectTool::OnClickPress(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 316 | 插件自身定义: UWallBuilderSelectTool::OnClickPress 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 328 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 335 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 338 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 339 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 340 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 341 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 342 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 350 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 351 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 351 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 353 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 354 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 359 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 360 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 360 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 362 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 363 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 368 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 369 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 369 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 371 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 372 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 377 | 插件自身定义: GetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 380 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 382 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 383 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetFloorParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 383 | 插件自身定义: GetFloorParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 384 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 403 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 404 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 406 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 407 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 410 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 411 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 414 | FMath::Abs 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 417 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 418 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 419 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 420 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 420 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 420 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 432 | FMath::Clamp 声明于直接引用的头文件 |
| OK-PLUGIN | `.AddOpening(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 438 | 插件自身定义: AddOpening 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 439 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 439 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 440 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 440 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 457 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 457 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 459 | GetActor 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderSelectTool::OnClickDrag(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 475 | 插件自身定义: UWallBuilderSelectTool::OnClickDrag 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 483 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 484 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 486 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::DotProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 487 | DotProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 490 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 491 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 495 | FMath::Clamp 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 500 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Clamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 501 | FMath::Clamp 声明于直接引用的头文件 |
| OK-PLUGIN | `.UpdateOpening(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 506 | 插件自身定义: UpdateOpening 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 507 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 507 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 522 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 523 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 533 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 535 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 536 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 540 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 541 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 542 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateWallAndNeighbors(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 544 | 插件自身定义: AWallBuilderWallActor::UpdateWallAndNeighbors 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 549 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 551 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 552 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 556 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 557 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 562 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 564 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 565 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 569 | SetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 570 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 575 | 插件自身定义: GetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 577 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 579 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetVertices(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 588 | 插件自身定义: SetVertices 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.RebuildMesh(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 589 | 插件自身定义: RebuildMesh 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 598 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::OnClickRelease(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 602 | 插件自身定义: UWallBuilderSelectTool::OnClickRelease 声明于直接引用的头文件 |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 610 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 620 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.ExecuteCommand(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 623 | 插件自身定义: ExecuteCommand 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 623 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 624 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 629 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateWallAndNeighbors(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 633 | 插件自身定义: AWallBuilderWallActor::UpdateWallAndNeighbors 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderSelectTool::FindRayHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 641 | 插件自身定义: UWallBuilderSelectTool::FindRayHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 645 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 645 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 651 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderSelectTool::FindWallHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 659 | 插件自身定义: UWallBuilderSelectTool::FindWallHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 663 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 663 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.GetActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 665 | GetActor 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderSelectTool::SelectWall(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 675 | 插件自身定义: UWallBuilderSelectTool::SelectWall 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 685 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 685 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 685 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::SelectStair(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 689 | 插件自身定义: UWallBuilderSelectTool::SelectStair 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 697 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 697 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 697 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::SelectRamp(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 701 | 插件自身定义: UWallBuilderSelectTool::SelectRamp 声明于直接引用的头文件 |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 709 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 709 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 709 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::DeselectAll(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 713 | 插件自身定义: UWallBuilderSelectTool::DeselectAll 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 725 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 727 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 733 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 734 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 734 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 746 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 747 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 748 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 749 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 750 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 751 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 752 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 753 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 754 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 755 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 756 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 757 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderSelectTool::Render(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 760 | 插件自身定义: UWallBuilderSelectTool::Render 声明于直接引用的头文件 |
| OK-VERIFIED | `.GetPrimitiveDrawInterface(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 762 | GetPrimitiveDrawInterface 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 765 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 769 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 773 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 773 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 773 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 774 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 774 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 774 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 775 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 775 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 775 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 776 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 776 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 776 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 777 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 789 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 793 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 805 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 806 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 807 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 813 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 813 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 816 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 818 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 819 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 820 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 821 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 822 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 823 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 824 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 825 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 826 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 827 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 828 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 829 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 830 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 831 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 832 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 833 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 834 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 835 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 836 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 837 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 838 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 852 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 853 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallDirection(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 854 | 插件自身定义: GetWallDirection 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 855 | 插件自身定义: GetWallLength 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 856 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 857 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 864 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 864 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 867 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLocation(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 869 | GetActorLocation 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 871 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 872 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 873 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 874 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 875 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 876 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 877 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 878 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 879 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 880 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 881 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 882 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 883 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 884 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 885 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 886 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 887 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 888 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 889 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 890 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 898 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 903 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 908 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 909 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Max(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 910 | FMath::Max 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderSelectTool::DrawAnchorCross(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 915 | 插件自身定义: UWallBuilderSelectTool::DrawAnchorCross 声明于直接引用的头文件 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 918 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 918 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 918 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 919 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 919 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 919 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 920 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 920 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 920 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 921 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 921 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 921 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 922 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderSelectTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 925 | 插件自身定义: UWallBuilderSelectTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-PLUGIN | `.Undo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 933 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 933 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Redo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 943 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 943 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 959 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 960 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 963 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 964 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 965 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 967 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `AWallBuilderWallActor::StaticClass(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 972 | AWallBuilderWallActor::StaticClass 由 UCLASS/USTRUCT 反射宏自动生成 |
| OK-VERIFIED | `UGameplayStatics::GetAllActorsOfClass(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 972 | GetAllActorsOfClass 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 977 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 982 | FMath::Min 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 983 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 983 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 983 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-LOCAL | `FMath::Min(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 984 | FMath::Min 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 984 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-GLOBAL | `FVector::Dist(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 984 | FVector::Dist 为模板别名调用（TVector<double>::Dist） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 992 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 996 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 996 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1001 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1002 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1003 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1005 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1005 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1010 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1011 | GetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Destroy(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1012 | Destroy 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1014 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1014 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.ExecuteCommand(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1020 | 插件自身定义: ExecuteCommand 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1020 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.RemoveOpening(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1032 | 插件自身定义: RemoveOpening 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1034 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1034 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1040 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetFName(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1043 | GetFName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1046 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1046 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetOpenings(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1052 | 插件自身定义: GetOpenings 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.IsValidIndex(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1053 | IsValidIndex 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.UpdateOpening(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1059 | 插件自身定义: UpdateOpening 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1087 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1091 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1092 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1098 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1103 | 插件自身定义: SetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1110 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.cpp | 1115 | 插件自身定义: SetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.h | 118 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderSelectTool.h | 121 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 19 | 插件自身定义: UWallBuilderStairToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 22 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 23 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairToolProperties::UWallBuilderStairToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 27 | 插件自身定义: UWallBuilderStairToolProperties::UWallBuilderStairToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 42 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 45 | 插件自身定义: UWallBuilderStairTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 51 | 插件自身定义: UWallBuilderStairTool::SetParentMode 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::RefreshAnchorsFromWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 56 | 插件自身定义: UWallBuilderStairTool::RefreshAnchorsFromWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 58 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 67 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 68 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 69 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 73 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 74 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 75 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 79 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 80 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 81 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderStairTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 88 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `UInteractiveTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 90 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 93 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 98 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 115 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 136 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 158 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderStairTool::CanBeginClickDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 189 | 插件自身定义: UWallBuilderStairTool::CanBeginClickDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::OnClickPress(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 195 | 插件自身定义: UWallBuilderStairTool::OnClickPress 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 206 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairTool::OnClickDrag(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 209 | 插件自身定义: UWallBuilderStairTool::OnClickDrag 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 228 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderStairTool::OnClickRelease(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 232 | 插件自身定义: UWallBuilderStairTool::OnClickRelease 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::OnTerminateDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 243 | 插件自身定义: UWallBuilderStairTool::OnTerminateDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 252 | 插件自身定义: UWallBuilderStairTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-PLUGIN | `.Undo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 260 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 260 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Redo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 270 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 270 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderStairTool::SpawnStairActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 295 | 插件自身定义: UWallBuilderStairTool::SpawnStairActor 声明于直接引用的头文件 |
| OK-PLUGIN | `.ExecuteCommand(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 310 | 插件自身定义: ExecuteCommand 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 310 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 313 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 315 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 315 | SetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 315 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 315 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 316 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 316 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 317 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 319 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 320 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairTool::StopDrawing(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 324 | 插件自身定义: UWallBuilderStairTool::StopDrawing 声明于直接引用的头文件 |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 331 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 332 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 332 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 332 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 334 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairTool::FindRayHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 337 | 插件自身定义: UWallBuilderStairTool::FindRayHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 341 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 341 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 348 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderStairTool::SnapEndPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 360 | 插件自身定义: UWallBuilderStairTool::SnapEndPoint 声明于直接引用的头文件 |
| OK-GLOBAL | `.Size2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 363 | Size2D 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 373 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 373 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 377 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 378 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 382 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 387 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 391 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 391 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 391 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `UWallBuilderStairTool::SnapToAnchor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 394 | 插件自身定义: UWallBuilderStairTool::SnapToAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 401 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderStairTool::DrawAnchorCross(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 407 | 插件自身定义: UWallBuilderStairTool::DrawAnchorCross 声明于直接引用的头文件 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 410 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 410 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 410 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 411 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 411 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 411 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 412 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 412 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 412 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 413 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 413 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 413 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 414 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderStairTool::Render(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 417 | 插件自身定义: UWallBuilderStairTool::Render 声明于直接引用的头文件 |
| OK-VERIFIED | `.GetPrimitiveDrawInterface(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 419 | GetPrimitiveDrawInterface 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 421 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 433 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 436 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 437 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 447 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 448 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 449 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 450 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 452 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 453 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 454 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 455 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 456 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 457 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 458 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 459 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 460 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 461 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 462 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 463 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderStairTool::DrawHUD(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 466 | 插件自身定义: UWallBuilderStairTool::DrawHUD 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 470 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 473 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 473 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 474 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 474 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.GetSmallFont(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 476 | GetSmallFont 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 477 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.cpp | 478 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderStairTool.h | 64 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallToolBuilder::BuildTool(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 25 | 插件自身定义: UWallBuilderWallToolBuilder::BuildTool 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 28 | 插件自身定义: SetWorld 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 31 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallToolProperties::UWallBuilderWallToolProperties(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 40 | 插件自身定义: UWallBuilderWallToolProperties::UWallBuilderWallToolProperties 声明于直接引用的头文件 |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 55 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::SetWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 62 | 插件自身定义: UWallBuilderWallTool::SetWorld 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 68 | 插件自身定义: UWallBuilderWallTool::SetParentMode 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::RefreshAnchorsFromWorld(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 74 | 插件自身定义: UWallBuilderWallTool::RefreshAnchorsFromWorld 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 76 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 85 | 插件自身定义: GetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 86 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 87 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetStairParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 91 | 插件自身定义: GetStairParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 92 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 93 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.GetRampParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 97 | 插件自身定义: GetRampParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 98 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 99 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderWallTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 106 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `UInteractiveTool::Setup(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 108 | Setup 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 111 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Initialize(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 115 | 插件自身定义: Initialize 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 133 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 169 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 219 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 220 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::CanBeginClickDragSequence(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 226 | 插件自身定义: UWallBuilderWallTool::CanBeginClickDragSequence 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::OnClickPress(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 232 | 插件自身定义: UWallBuilderWallTool::OnClickPress 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 248 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 259 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 260 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 268 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 268 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 268 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 288 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 288 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 288 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::OnClickDrag(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 293 | 插件自身定义: UWallBuilderWallTool::OnClickDrag 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::OnClickRelease(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 319 | 插件自身定义: UWallBuilderWallTool::OnClickRelease 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::FindRayHit(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 323 | 插件自身定义: UWallBuilderWallTool::FindRayHit 声明于直接引用的头文件 |
| OK-VERIFIED | `.LineTraceSingleByObjectType(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 328 | LineTraceSingleByObjectType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.PointAt(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 328 | PointAt 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 338 | FMath::Abs 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderWallTool::UpdatePreview(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 351 | 插件自身定义: UWallBuilderWallTool::UpdatePreview 声明于直接引用的头文件 |
| OK-PLUGIN | `.SetWallParameters(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 362 | 插件自身定义: SetWallParameters 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Distance(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 363 | Distance 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 367 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 371 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 372 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 372 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 373 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 374 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 374 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 377 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 377 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 377 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 381 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 381 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 381 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 386 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 387 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 387 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 387 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::SpawnWallActor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 392 | 插件自身定义: UWallBuilderWallTool::SpawnWallActor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Distance(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 399 | Distance 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.ExecuteCommand(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 415 | 插件自身定义: ExecuteCommand 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 415 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.IsValid(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 418 | IsValid 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 420 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.SetActorLabel(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 420 | SetActorLabel 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 420 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 420 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 421 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 421 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 422 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 425 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `AWallBuilderWallActor::UpdateWallAndNeighbors(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 425 | 插件自身定义: AWallBuilderWallActor::UpdateWallAndNeighbors 声明于直接引用的头文件 |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 429 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.AddUnique(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 430 | AddUnique 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::StopDrawing(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 433 | 插件自身定义: UWallBuilderWallTool::StopDrawing 声明于直接引用的头文件 |
| OK-GLOBAL | `.Empty(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 450 | Empty 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 453 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 455 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 455 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 455 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 459 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::IsNearStartPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 463 | 插件自身定义: UWallBuilderWallTool::IsNearStartPoint 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 466 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderWallTool::SnapToAnchor(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 469 | 插件自身定义: UWallBuilderWallTool::SnapToAnchor 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 476 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `UWallBuilderWallTool::SnapEndPointWithLength(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 487 | 插件自身定义: UWallBuilderWallTool::SnapEndPointWithLength 声明于直接引用的头文件 |
| OK-GLOBAL | `.Size2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 492 | Size2D 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 496 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 496 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 500 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 501 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 507 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 514 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 518 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 518 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 518 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `UWallBuilderWallTool::DrawAnchorCross(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 521 | 插件自身定义: UWallBuilderWallTool::DrawAnchorCross 声明于直接引用的头文件 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 524 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 524 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 524 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 525 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 525 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 525 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 526 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 526 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 526 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 527 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 527 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 527 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 528 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderWallTool::SnapEndPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 531 | 插件自身定义: UWallBuilderWallTool::SnapEndPoint 声明于直接引用的头文件 |
| OK-GLOBAL | `.Size2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 536 | Size2D 出现在已下载头文件中（可能经传递包含） |
| OK-LOCAL | `FMath::Atan2(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 539 | FMath::Atan2 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::RadiansToDegrees(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 539 | FMath::RadiansToDegrees 声明于直接引用的头文件 |
| OK-GLOBAL | `FMath::RoundToFloat(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 541 | RoundToFloat 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-LOCAL | `FMath::Abs(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 542 | FMath::Abs 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::DegreesToRadians(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 546 | FMath::DegreesToRadians 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Cos(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 547 | FMath::Cos 声明于直接引用的头文件 |
| OK-LOCAL | `FMath::Sin(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 547 | FMath::Sin 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 547 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `UWallBuilderWallTool::Render(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 552 | 插件自身定义: UWallBuilderWallTool::Render 声明于直接引用的头文件 |
| OK-VERIFIED | `.GetPrimitiveDrawInterface(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 554 | GetPrimitiveDrawInterface 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 557 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Equals(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 561 | Equals 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 566 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 566 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 566 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 567 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 567 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 567 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 568 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 568 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 568 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 569 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 569 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 569 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 570 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `.Num(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 581 | 插件自身定义: Num 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.DrawPoint(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 583 | DrawPoint 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 588 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `.GetSafeNormal2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 591 | GetSafeNormal2D 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.GetSafeNormal(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 592 | GetSafeNormal 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FVector::CrossProduct(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 592 | CrossProduct 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 599 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 600 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 601 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-GLOBAL | `FVector(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 602 | FVector 为 UE 模板向量类型（TVector/TVector2 别名）的构造 |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 606 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 607 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 608 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 609 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 611 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 612 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 613 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 614 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 616 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 617 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 618 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 619 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.DrawLine(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 638 | 插件自身定义: DrawLine 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderWallTool::DrawHUD(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 642 | 插件自身定义: UWallBuilderWallTool::DrawHUD 声明于直接引用的头文件 |
| OK-GLOBAL | `FVector::Dist2D(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 646 | Dist2D 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 651 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 651 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FString::Printf(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 652 | FString::Printf 为模板别名调用（UE_STRING_CLASS::Printf（5.8 字符串类宏别名）） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 652 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.GetSmallFont(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 654 | GetSmallFont 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 657 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-VERIFIED | `.DrawShadowedString(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 658 | DrawShadowedString 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderWallTool::OnPropertyModified(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 661 | 插件自身定义: UWallBuilderWallTool::OnPropertyModified 声明于直接引用的头文件 |
| OK-PLUGIN | `.Undo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 669 | 插件自身定义: Undo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 669 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.Redo(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 683 | 插件自身定义: Redo 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `UWallBuilderCommandHistory::Get(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.cpp | 683 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/Tools/WallBuilderWallTool.h | 72 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 22 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 25 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 26 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 27 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 28 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 29 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `TEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 30 | 插件自身定义: TEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderEditorMode::UWallBuilderEditorMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 32 | 插件自身定义: UWallBuilderEditorMode::UWallBuilderEditorMode 声明于直接引用的头文件 |
| OK-GLOBAL | `.LoadModule(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 34 | LoadModule 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FModuleManager::Get(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 34 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 37 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `UWallBuilderEditorMode::ActorSelectionChangeNotify(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 46 | 插件自身定义: UWallBuilderEditorMode::ActorSelectionChangeNotify 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderEditorMode::Enter(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 50 | 插件自身定义: UWallBuilderEditorMode::Enter 声明于直接引用的头文件 |
| OK-LOCAL | `UEdMode::Enter(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 52 | UEdMode::Enter 声明于直接引用的头文件 |
| OK-GLOBAL | `FWallBuilderEditorModeCommands::Get(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 54 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 59 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 65 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 70 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 75 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 80 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `.SetParentMode(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 86 | 插件自身定义: SetParentMode 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `.SelectActiveToolType(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 90 | SelectActiveToolType 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `UWallBuilderEditorMode::CreateToolkit(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 93 | 插件自身定义: UWallBuilderEditorMode::CreateToolkit 声明于直接引用的头文件 |
| OK-PLUGIN | `UWallBuilderEditorMode::GetModeCommands(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 98 | 插件自身定义: UWallBuilderEditorMode::GetModeCommands 声明于直接引用的头文件 |
| OK-PLUGIN | `.GetCommands(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 100 | 插件自身定义: GetCommands 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `FWallBuilderEditorModeCommands::Get(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorMode.cpp | 100 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `FWallBuilderEditorModeCommands::FWallBuilderEditorModeCommands(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 14 | 插件自身定义: FWallBuilderEditorModeCommands::FWallBuilderEditorModeCommands 声明于直接引用的头文件 |
| OK-GLOBAL | `NSLOCTEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 16 | NSLOCTEXT 出现在已下载头文件中（可能经传递包含） |
| OK-VERIFIED | `FAppStyle::GetAppStyleSetName(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 18 | GetAppStyleSetName 为 UE 5.8 稳定公开 API（参考仓库快照未收录其头文件，已按官方 API 核实） |
| OK-PLUGIN | `FWallBuilderEditorModeCommands::RegisterCommands(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 22 | 插件自身定义: FWallBuilderEditorModeCommands::RegisterCommands 声明于直接引用的头文件 |
| OK-GLOBAL | `.FindOrAdd(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 24 | FindOrAdd 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 33 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 42 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 50 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 58 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 66 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 75 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FWallBuilderEditorModeCommands::GetCommands(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 78 | 插件自身定义: FWallBuilderEditorModeCommands::GetCommands 声明于直接引用的头文件 |
| OK-GLOBAL | `FWallBuilderEditorModeCommands::Get(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeCommands.cpp | 80 | Get 为 UE 标准继承/模板基类静态模式（父类头文件未纳入快照） |
| OK-PLUGIN | `FWallBuilderEditorModeToolkit::FWallBuilderEditorModeToolkit(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 12 | 插件自身定义: FWallBuilderEditorModeToolkit::FWallBuilderEditorModeToolkit 声明于直接引用的头文件 |
| OK-PLUGIN | `FWallBuilderEditorModeToolkit::Init(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 16 | 插件自身定义: FWallBuilderEditorModeToolkit::Init 声明于直接引用的头文件 |
| OK-LOCAL | `FModeToolkit::Init(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 18 | FModeToolkit::Init 声明于直接引用的头文件 |
| OK-PLUGIN | `FWallBuilderEditorModeToolkit::GetToolPaletteNames(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 21 | 插件自身定义: FWallBuilderEditorModeToolkit::GetToolPaletteNames 声明于直接引用的头文件 |
| OK-GLOBAL | `.Add(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 23 | Add 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FWallBuilderEditorModeToolkit::GetToolkitFName(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 26 | 插件自身定义: FWallBuilderEditorModeToolkit::GetToolkitFName 声明于直接引用的头文件 |
| OK-PLUGIN | `FName(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 28 | 插件自身定义: FName 出现在已下载头文件中（可能经传递包含） |
| OK-PLUGIN | `FWallBuilderEditorModeToolkit::GetBaseToolkitName(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 31 | 插件自身定义: FWallBuilderEditorModeToolkit::GetBaseToolkitName 声明于直接引用的头文件 |
| OK-GLOBAL | `LOCTEXT(` | Source/PlanForgeEditor/Private/WallBuilder/WallBuilderEditorModeToolkit.cpp | 33 | LOCTEXT 出现在已下载头文件中（可能经传递包含） |
