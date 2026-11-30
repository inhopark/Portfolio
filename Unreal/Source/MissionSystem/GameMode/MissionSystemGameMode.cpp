#include "MissionSystemGameMode.h"
#include "Controllers/MainPlayerController.h"
#include "Manager/UIManager.h"
#include "Manager/CharManager.h"
#include "Manager/MissionManager.h"
#include "Engine/GameInstance.h"

AMissionSystemGameMode::AMissionSystemGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMainPlayerController::StaticClass();
}

void AMissionSystemGameMode::StartPlay()
{
	Super::StartPlay();

	InitManager();
}

void AMissionSystemGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
}

void AMissionSystemGameMode::InitManager()
{
	UGameInstance* GameInstance = GetGameInstance();
	if(GameInstance == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## MissionSystemGameMode ## InitManager ## Error : GameInstance Is Null"));
		return;
	}

	UUIManager* UIManager = GameInstance->GetSubsystem<UUIManager>();
	if(UIManager != nullptr)
	{
		UIManager->Initialize();
	}

	UCharManager* CharManager = GameInstance->GetSubsystem<UCharManager>();
	if(CharManager != nullptr)
	{
		CharManager->Initialize();
	}

	UMissionManager* MissionManager = GameInstance->GetSubsystem<UMissionManager>();
	if(MissionManager != nullptr)
	{
		MissionManager->Initialize();
	}
}
