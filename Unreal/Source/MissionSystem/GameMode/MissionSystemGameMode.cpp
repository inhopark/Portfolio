#include "MissionSystemGameMode.h"
#include "Controllers/MainPlayerController.h"
#include "Manager/UIManager.h"
#include "Manager/CharManager.h"
#include "Manager/MissionManager.h"
#include "DataAsset/PawnData.h"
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

UClass* AMissionSystemGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	const UPawnData* LoadedPawnData = GetPawnData();
	if(LoadedPawnData != nullptr)
	{
		UClass* PawnClass = LoadedPawnData->GetPawnClass();
		if(PawnClass != nullptr)
		{
			return PawnClass;
		}
	}

	return Super::GetDefaultPawnClassForController_Implementation(InController);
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

const UPawnData* AMissionSystemGameMode::GetPawnData()
{
	if(PawnData != nullptr)
	{
		return PawnData;
	}

	PawnData = LoadObject<UPawnData>(nullptr, PawnDataPath);
	if(PawnData == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## MissionSystemGameMode ## GetPawnData ## Error : PawnData Load Failed ## Path : %s"), PawnDataPath);
	}

	return PawnData;
}
