using UnrealBuildTool;

public class OchreKitTarget : TargetRules
{
    public OchreKitTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("OchreKit");
    }
}
