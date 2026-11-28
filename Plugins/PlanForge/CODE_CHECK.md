# PlanForge UE 5.8 代码检查报告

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
