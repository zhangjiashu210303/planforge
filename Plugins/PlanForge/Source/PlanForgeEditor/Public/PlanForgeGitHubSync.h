#pragma once

#include "CoreMinimal.h"

class UPlanForgeFloorPlan;

/**
 * 把平面图资产导出为 JSON，并把 .uasset 与 JSON 一起提交到 GitHub 仓库。
 * 令牌读取顺序：环境变量 PLANFORGE_GITHUB_TOKEN -> GITHUB_TOKEN -> Config/DefaultPlanForge.ini 的 GitHubToken。
 * 仓库与路径可在 DefaultPlanForge.ini 中配置。
 */
class PLANFORGEEDITOR_API FPlanForgeGitHubSync
{
public:
    static bool SyncFloorPlan(UPlanForgeFloorPlan* Asset, FString* OutMessage = nullptr);
    static FString ExportToJson(UPlanForgeFloorPlan* Asset);

    /**
     * 从 JSON 反序列化平面图（HTML 版导出的格式），覆盖 Asset 的内容。
     * @return 是否成功解析并至少还原出一个图元/图层
     */
    static bool ImportFromJson(UPlanForgeFloorPlan* Asset, const FString& Json, FString* OutMessage = nullptr);

private:
    static FString GetConfigString(const FString& Key, const FString& Default);
    static bool PutFile(const FString& RepoPath, const FString& Base64Content, const FString& Message, FString& OutError);
    static bool Request(const FString& Verb, const FString& Url, const FString& Body, int32& OutStatus, FString& OutResponse);
};
