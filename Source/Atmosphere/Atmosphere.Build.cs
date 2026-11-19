// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Atmosphere : ModuleRules
{
	public Atmosphere(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Atmosphere",
			"Atmosphere/Variant_Platforming",
			"Atmosphere/Variant_Platforming/Animation",
			"Atmosphere/Variant_Combat",
			"Atmosphere/Variant_Combat/AI",
			"Atmosphere/Variant_Combat/Animation",
			"Atmosphere/Variant_Combat/Gameplay",
			"Atmosphere/Variant_Combat/Interfaces",
			"Atmosphere/Variant_Combat/UI",
			"Atmosphere/Variant_SideScrolling",
			"Atmosphere/Variant_SideScrolling/AI",
			"Atmosphere/Variant_SideScrolling/Gameplay",
			"Atmosphere/Variant_SideScrolling/Interfaces",
			"Atmosphere/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
