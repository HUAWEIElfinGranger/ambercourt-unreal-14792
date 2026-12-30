using UnrealBuildTool;

public class AmberCourtEditorTarget : TargetRules
{
    public AmberCourtEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("AmberCourt");
    }
}
