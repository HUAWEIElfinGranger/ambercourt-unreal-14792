using UnrealBuildTool;

public class AmberCourtTarget : TargetRules
{
    public AmberCourtTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("AmberCourt");
    }
}
