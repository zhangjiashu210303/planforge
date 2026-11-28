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

private:
    static FString GetConfigString(const FString& Key, const FString& Default);
    static bool PutFile(const FString& RepoPath, const FString& Base64Content, const FString& Message, FString& OutError);
    static bool Request(const FString& Verb, const FString& Url, const FString& Body, int32& OutStatus, FString& OutResponse);
};
