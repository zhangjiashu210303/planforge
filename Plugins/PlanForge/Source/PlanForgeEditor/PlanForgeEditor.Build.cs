using UnrealBuildTool;
using System.IO;

public class PlanForgeEditor : ModuleRules
{
    public PlanForgeEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // WallBuilder 工具 / 编辑器模式源码
        PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "Private", "WallBuilder"));

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "PlanForge",
            "Slate",
            "SlateCore"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "UnrealEd",
            "AssetTools",
            "EditorStyle",
            "EditorFramework",
            "PropertyEditor",
            "InputCore",
            "Json",
            "JsonUtilities",
            "Http",
            "Projects",
            "EditorScriptingUtilities",
            "WorkspaceMenuStructure",
            // === WallBuilder 合并所需 ===
            "LevelEditor",
            "InteractiveToolsFramework",
            "EditorInteractiveToolsFramework",
            "DesktopPlatform"
        });
    }
}
