#include "MainPlayerController.h"
#include "Manager/UIManager.h"
#include "Controllers/MissionAutoCycleController.h"

void AMainPlayerController::BeginPlay()
{
	Super::BeginPlay();

	InitManager();

	AutoCycleController = NewObject<UMissionAutoCycleController>(this);
	AutoCycleController->Initialize();
}

void AMainPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if(AutoCycleController != nullptr)
	{
		AutoCycleController->Deinitialize();
		AutoCycleController = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AMainPlayerController::ToggleAutoCycleMode()
{
	if(AutoCycleController == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## MainPlayerController ## ToggleAutoCycleMode ## Error : AutoCycleController Is Null"));
		return;
	}

	AutoCycleController->ToggleAutoCycleMode();
}

void AMainPlayerController::InitManager()
{
	UUIManager* UIManager = GetSubsystem<UUIManager>();
	if(UIManager != nullptr)
	{
		UIManager->InitializeUI(this);
	}
}
