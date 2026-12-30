using UnrealBuildTool;

public class OchreKitEditorTarget : TargetRules
{
    public OchreKitEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("OchreKit");
    }
}
