#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/HUD.h"
#include "Resolve.h"
#include "DuskMode.generated.h"

UCLASS()
class AMBERCOURT_API AAmberCourtMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AAmberCourtMode();
};
UCLASS()
class AMBERCOURT_API AOathKeeper : public APlayerController
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual bool InputKey(const FInputKeyEventArgs& Args) override;
    void ReviewStep();
    static constexpr bool Yard=false;
    Oath::State Party;
    FString Sequence;
    bool Review=false;
    int Cursor=0,Delay=24,Shot=0;
    double LastTurn=-1;
};
UCLASS()
class AMBERCOURT_API AOathScreen : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    float Left=0,Top=0,Unit=1;
};

