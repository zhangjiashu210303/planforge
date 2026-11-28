# PlanForge UE 5.8 代码检查报告

## 功能补全（v2.1.0，本轮）

按与 HTML 版对齐的目标，补齐此前缺失的四项能力：

| # | 缺口 | 实现 |
|---|---|---|
| 1 | 拼搭后无法指定材质 | `FPlanForgeModuleEntry` 新增 `Material`（`TSoftObjectPtr<UMaterialInterface>`）；`RebuildBuilding` 按 (网格,材质) 分组 ISM 并 `SetMaterial`，蓝图模块覆盖子 Actor 全部网格组件材质 |
| 2 | 画布无撤销/重做/删除 | `SPlanForgeCanvas` 增加 100 步快照撤销栈，`Undo`/`Redo`/`DeleteSelection`，工具栏加对应按钮；Ctrl+Z/Ctrl+Shift+Z/Ctrl+Y/Delete 快捷键 |
| 3 | 选中图元无法拖动 | 选择工具下命中后记录快照并实时平移（墙/标注用端点，其余用左上角），仅实际位移时压入撤销栈 |
| 4 | 无真正自定义 Slate 样式集 | 新增 `PlanForgeStyle.h/.cpp`：`FSlateStyleSet` + `FSlateStyleRegistry` 注册 7 个图标 brush，工具栏按钮改用自定义图标+文字，编辑器模式图标改用 `PlanForgeStyle` |

快捷键映射与 HTML 版对齐：V 选择 / W 墙 / R 房间 / D 门 / N 窗 / C 柱 / F 沙发 / B 床 / U 桌椅 / M 标注 / T 文字 / L 测距 / 0 适应窗口 / Delete 删除 / Esc 取消。

补充下载 4 个 UE5.8 头文件到核验快照（IPluginManager.h / SlateStyle.h / SlateStyleRegistry.h / SlateColor.h）。最终核验：**55 源文件、2313 调用点、0 FAIL / 0 WARN**；括号与 generated.h 顺序检查通过。

## 渲染/编译缺陷修复（上一轮，代码层面逐项核实）

按“渲染不得有代码层面问题”的目标，对全部 53 个源文件做了专项审查，发现并修复以下**真实缺陷**：

| # | 缺陷 | 影响 | 修复 |
|---|---|---|---|
| 1 | `FPlanForgeObject` 缺少 `X`/`Y` 成员，但画布绘制、命中检测、建筑生成共 20+ 处引用 `Obj.X`/`Obj.Y` | **编译失败** | 在 `PlanForgeTypes.h` 补齐 `double X/Y` |
| 2 | `SPlanForgeCanvas::WorldToScreen` 返回绝对坐标，调用处又套 `LocalToAbsolute`，再传给需要局部坐标的 `MakeLines`/`MakeText` | **所有绘制内容整体偏移（双重 transform）** | `WorldToScreen` 改为返回 widget 局部坐标，移除全部 9 处多余 `LocalToAbsolute` |
| 3 | JSON 导出漏掉 `x`/`y` 字段 | 与 HTML 版格式不兼容、坐标丢失 | `PlanForgeGitHubSync.cpp` 补 `x`/`y` 导出 |
| 4 | 11 个头文件使用 `UMaterialInterface*` 但无前向声明 | 头文件单独包含时 `UMaterialInterface` 未声明 | 全部补 `class UMaterialInterface;` |
| 5 | `Build.cs` 依赖了 UE5.8 不存在的 `EditorInteractiveToolsFramework` 模块 | **模块编译失败** | 移除；`EdModeInteractiveToolsContext.h` 实际属 `UnrealEd`（已在依赖中） |

在线核实的 UE5.8 API 签名：`MakeLines(TArray<FVector2f>)`、`MakeText`、`UEdMode::RegisterTool`、`IToolManager::SelectActiveToolType`、`FGeometry::ToPaintGeometry` —— 均匹配。

## WallBuilder 合并（v2.0.0）

- 已将 WallBuilder 的 6 个工具（Select / Wall / Floor / Stair / Ramp / Reference）、EditorMode、Toolkit、Commands、命令历史与全部图标并入 PlanForge 插件。
- `WALLBUILDER_API` 已按所属模块改为 `PLANFORGE_API` / `PLANFORGEEDITOR_API`；独立 `WallBuilder` 模块与 `.uplugin` 不再存在。
- **静态网格体化**：5 个 Actor 的 `UProceduralMeshComponent` 全部移除，改用 `UInstancedStaticMeshComponent` + `/Engine/BasicShapes/Cube`（参考图用 `Plane`）。
- 5.8 头文件路径修正：`WallBuilderEditorMode.cpp` 使用 `Tools/EdModeInteractiveToolsContext.h`（已在线核实 5.8.4 仓库中该路径存在）。
- 编辑器模式改为在 `FPlanForgeEditorModule::StartupModule()` 中通过 `FEditorModeRegistry::RegisterMode` 注册（原 WallBuilder 插件未注册，属修复）。
- `ProceduralMeshComponent` 插件依赖已从 `.uplugin` 与 Build.cs 中移除。

## 头文件来源

- 仓库：`454812511/UnrealEngine-5.8.4`（UE 5.8.4 源码公开快照）
- 分支：`main`
- 已下载到：`/workspace/UE5.8-Headers/`
- 数量：46 个头文件，覆盖 Runtime / Editor / Developer / Slate / HTTP / Json / EditorScriptingUtilities

## 检查结果

| 检查项 | 结果 |
|---|---|
| 插件源码 include 总数 | 40 |
| 能在已下载 UE5.8 头文件中解析 | 40 / 40 |
| 缺失 include | 0 |
| 花括号 / 圆括号平衡 | 通过 |
| `UCLASS` / `USTRUCT` 的 `.generated.h` 顺序 | 通过（均为最后一个 include） |
| `.uplugin` JSON 与 `EngineVersion` | 通过（`5.8.0`） |
| 已废弃 API 模式扫描 | 通过（无残留） |

## 按 5.8 头文件修正的问题

1. **`FSlateDrawElement::MakeLines` 参数类型**
   - 5.8 将绘制元素移到 `Rendering/DrawElementTypes.h`。
   - 在关闭 Slate 向量弃用机制时，只接受 `TArray<FVector2f>`。
   - 已将画布网格、选中框、预览线全部改为 `FVector2f`。

2. **`FActorFactoryAssetProxy::AddActorFactory` 已移除**
   - 5.8 的 `AssetSelection.h` 中该代理只保留查询/放置接口。
   - 改为依赖 `UActorFactory::bShouldAutoRegister` 自动注册，删除手动注册代码。

3. **`UActorFactory::GetAssetClass()` 不存在**
   - 已删除该 override。
   - 拖拽匹配仍由 `CanCreateActorFrom` + `GetDefaultActor` + `PostSpawnActor` 完成。

4. **`FPackageName::LongPackageNameToFilename` 返回值变化**
   - 5.8 返回 `FString`，不再通过出参返回。
   - 已改为直接接收返回值。

5. **`FBase64::Encode(const FString&)` 的编码问题**
   - 为避免中文 JSON 使用本地 ANSI 编码，改为 `FTCHARToUTF8` 后按 UTF-8 字节编码。

6. **头文件大小写**
   - `HAL/PlatformFilemanager.h` → `HAL/PlatformFileManager.h`。

7. **Slate 颜色画刷**
   - 不再使用 `FSlateColorBrush`。
   - 画布背景改用 `FCoreStyle::Get().GetBrush("WhiteBrush")` + Tint。

8. **异步 HTTP 回调悬空引用**
   - 同步等待中的状态改为 `TSharedPtr<FRequestState>` 捕获，避免超时后回调访问栈变量。

9. **多层锚点**
   - 图层新增稳定 `Key`（walls/openings/...）。
   - 每个对象生成时按所属图层读取 `Anchor` 与 `ZOffset`，实现每层独立锚点、上下对齐。

## 仍需在引擎内验证

当前沙箱没有安装 UE 5.8，无法执行 UnrealBuildTool / UHT 编译与编辑器运行，因此以下项目需要在你的工程里最终确认：

- UHT 生成的反射代码与 `generated.h` 链接
- Slate 布局属性在 5.8 的编译兼容性（如 `SBox::WidthOverride`、`SSpacer`）
- `UEditorAssetLibrary` 模块在目标工程中的可用性
- GitHub 同步的实际网络请求与令牌权限
- 建筑 Actor 的实例化效果与模块网格比例

建议首次编译命令：

```powershell
# 在项目根目录
GenerateProjectFiles.bat
# 或
UnrealBuildTool.exe MyProjectEditor Win64 Development -Project="MyProject.uproject" -WaitMutex
```
