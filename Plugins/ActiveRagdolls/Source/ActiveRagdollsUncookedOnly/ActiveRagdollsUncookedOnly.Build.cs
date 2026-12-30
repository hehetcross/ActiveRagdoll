using UnrealBuildTool;

public class ActiveRagdollsUncookedOnly : ModuleRules
{
	public ActiveRagdollsUncookedOnly(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new[]
		{
			"Core", "CoreUObject", "Engine", "ActiveRagdollsRuntime",
			"AnimGraph", "BlueprintGraph", "UnrealEd"
		});
	}
}
