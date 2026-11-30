#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MissionSystemGameMode.generated.h"

UCLASS(minimalapi)
class AMissionSystemGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	AMissionSystemGameMode();

	virtual void StartPlay() override;

protected:

	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

private:

	void InitManager();

};// end class
