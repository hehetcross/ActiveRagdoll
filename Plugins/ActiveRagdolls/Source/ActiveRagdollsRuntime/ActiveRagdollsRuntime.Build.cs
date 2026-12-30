using UnrealBuildTool;

public class ActiveRagdollsRuntime : ModuleRules
{
	public ActiveRagdollsRuntime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
	}
}
