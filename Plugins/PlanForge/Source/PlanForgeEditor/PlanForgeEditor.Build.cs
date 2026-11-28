using UnrealBuildTool;

public class PlanForgeEditor : ModuleRules
{
    public PlanForgeEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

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
            "WorkspaceMenuStructure"
        });
    }
}
