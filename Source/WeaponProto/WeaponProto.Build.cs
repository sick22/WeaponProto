// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class WeaponProto : ModuleRules
{
	public WeaponProto(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"WeaponProto",
			"WeaponProto/Variant_Platforming",
			"WeaponProto/Variant_Platforming/Animation",
			"WeaponProto/Variant_Combat",
			"WeaponProto/Variant_Combat/AI",
			"WeaponProto/Variant_Combat/Animation",
			"WeaponProto/Variant_Combat/Gameplay",
			"WeaponProto/Variant_Combat/Interfaces",
			"WeaponProto/Variant_Combat/UI",
			"WeaponProto/Variant_SideScrolling",
			"WeaponProto/Variant_SideScrolling/AI",
			"WeaponProto/Variant_SideScrolling/Gameplay",
			"WeaponProto/Variant_SideScrolling/Interfaces",
			"WeaponProto/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
