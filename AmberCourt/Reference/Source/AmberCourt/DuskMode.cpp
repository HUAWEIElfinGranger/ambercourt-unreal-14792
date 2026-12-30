#include "DuskMode.h"
#include "InputCoreTypes.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealClient.h"

AAmberCourtMode::AAmberCourtMode()
{
    DefaultPawnClass=nullptr;
    HUDClass=AOathScreen::StaticClass();
    PlayerControllerClass=AOathKeeper::StaticClass();
}

namespace
{
const char Runes[]="QWEASDXBRH12";
const FKey& OathKey(int k)
{
    static const FKey Keys[]={EKeys::Q,EKeys::W,EKeys::E,EKeys::A,EKeys::S,EKeys::D,
        EKeys::Enter,EKeys::BackSpace,EKeys::R,EKeys::H,EKeys::One,EKeys::Two};
    return Keys[k];
}
}
void AOathKeeper::BeginPlay()
{
    Super::BeginPlay();
    SetShowMouseCursor(false);
    SetInputMode(FInputModeGameOnly());
    Review=FParse::Value(FCommandLine::Get(),TEXT("OathRoute="),Sequence)&&!Sequence.IsEmpty();
    UE_LOG(LogTemp,Display,TEXT("COURT_START yard=%d replay=%d"),int(Yard),int(Review));
}
bool AOathKeeper::InputKey(const FInputKeyEventArgs& Args)
{
    if(Review&&!Args.IsSimulatedInput())return Super::InputKey(Args);
    if(!Review&&Args.Key==EKeys::Escape&&Args.Event==IE_Pressed){
        UKismetSystemLibrary::QuitGame(this,this,EQuitPreference::Quit,false);return true;
    }
    for(int k=0;Runes[k];++k){
        if(Args.Key!=OathKey(k))continue;
        if(Args.Event==IE_Pressed){
            const bool resolved=Runes[k]=='X'&&Party.page==Oath::Tactics&&!Party.guide&&!Party.Error();
            Party.Key(Runes[k]);
            if(resolved)LastTurn=FPlatformTime::Seconds();
            else if(Party.page!=Oath::Tactics)LastTurn=-1;
        }
        return true;
    }
    return Super::InputKey(Args);
}
void AOathKeeper::ReviewStep()
{
    if(!Review||--Delay>0)return;
    if(Cursor>=Sequence.Len()){
        UE_LOG(LogTemp,Display,TEXT("COURT_END pictures=%d"),Shot);
        FPlatformMisc::RequestExit(false); Review=false;return;
    }
    const TCHAR op=Sequence[Cursor++];
    if(op=='@'){
        const auto& s=Party;
        ++Shot;
        UE_LOG(LogTemp,Display,TEXT("COURT_SHOT i=%d page=%d gate=%d turn=%d used=%d ibis=%d lune=%d foe=%d light=%d cracks=%d path=%d gift=%d brand=%d burn=%d cool=%d a=%d b=%d note=%d stops=%d dmg=%d taken=%d points=%d help=%d"),
            Shot,s.page,s.gate,s.round,s.used,s.ibis,s.lune,s.foe,s.light,s.fracture,s.first,s.second,s.brand,s.burn,s.cool,s.left,s.right,s.notice,s.stuns,s.dealt,s.scars,s.Score(),int(s.guide));
        const FString file=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/FString::Printf(TEXT("Oath_%02d.png"),Shot));
        FScreenshotRequest::RequestScreenshot(file,false,false);
        Delay=6;return;
    }
    for(int k=0;Runes[k];++k)if(op==TCHAR(Runes[k])){
        InputKey(FInputKeyEventArgs::CreateSimulated(OathKey(k),IE_Pressed,1.f));
        InputKey(FInputKeyEventArgs::CreateSimulated(OathKey(k),IE_Repeat,1.f));
        InputKey(FInputKeyEventArgs::CreateSimulated(OathKey(k),IE_Released,0.f));
        return;
    }
}

