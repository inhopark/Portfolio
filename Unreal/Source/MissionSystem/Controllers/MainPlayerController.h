#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MainPlayerController.generated.h"

class UMissionAutoCycleController;

UCLASS()
class MISSIONSYSTEM_API AMainPlayerController : public APlayerController
{
	GENERATED_BODY()

private:

	UPROPERTY()
	TObjectPtr<UMissionAutoCycleController> AutoCycleController = nullptr;

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:

	UFUNCTION(Exec)
	void ToggleAutoCycleMode();

};// end class
