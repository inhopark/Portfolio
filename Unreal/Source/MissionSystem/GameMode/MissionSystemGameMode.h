#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MissionSystemGameMode.generated.h"

class UPawnData;

UCLASS(minimalapi)
class AMissionSystemGameMode : public AGameModeBase
{
	GENERATED_BODY()

private:

	static constexpr const TCHAR* PawnDataPath = TEXT("/Game/DataAsset/PawnData.PawnData");

	UPROPERTY()
	TObjectPtr<const UPawnData> PawnData = nullptr;

public:

	AMissionSystemGameMode();

	virtual void StartPlay() override;

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

private:

	void InitManager();

	const UPawnData* GetPawnData();

};// end class
