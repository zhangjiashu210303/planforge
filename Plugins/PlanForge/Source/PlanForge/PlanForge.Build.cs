using UnrealBuildTool;
using System.IO;

public class PlanForge : ModuleRules
{
    public PlanForge(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // WallBuilder 合并进来的 Actor / 命令历史放在 Public/WallBuilder 子目录
        PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "Public", "WallBuilder"));
        PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "Private", "WallBuilder"));

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "Slate",
            "SlateCore"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Json",
            "JsonUtilities"
        });
    }
}
