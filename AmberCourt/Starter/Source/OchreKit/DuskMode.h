#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/HUD.h"
#include "Resolve.h"
#include "DuskMode.generated.h"

UCLASS()
class OCHREKIT_API AOchreKitMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AOchreKitMode();
};
UCLASS()
class OCHREKIT_API AOathKeeper : public APlayerController
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual bool InputKey(const FInputKeyEventArgs& Args) override;
    void ReviewStep();
    static constexpr bool Yard=true;
    Oath::State Party;
    FString Sequence;
    bool Review=false;
    int Cursor=0,Delay=24,Shot=0;
    double LastTurn=-1;
};
UCLASS()
class OCHREKIT_API AOathScreen : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    float Left=0,Top=0,Unit=1;
};

