#include "MissionManager.h"
#include "Factory/MissionFactory.h"
#include "Manager/UIManager.h"
#include "UMG/MainMissionWidget.h"
#include "UMG/MissionResultWidget.h"
#include "Character/User/MissionSystemCharacter.h"
#include "Character/NPC/NPC.h"
#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"

void UMissionManager::Initialize()
{
	UGameInstance* GameInstance = GetGameInstance();
	if(GameInstance == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## MissionManager ## Initialize ## Error : GameInstance Is Null"));
		return;
	}

	UIManager = GameInstance->GetSubsystem<UUIManager>();

	MissionFactory = NewObject<UMissionFactory>(this);
	MissionFactory->Initialize();
}

void UMissionManager::FailCurrentMission()
{
	if(CurrentMission != nullptr)
	{
		CurrentMission->FailedMission();
	}
}

float UMissionManager::GetMissionRemainingTime() const
{
	if(CurrentMission == nullptr)
	{
		return -1.0f;
	}

	return CurrentMission->GetMinigameRemainingTime();
}

float UMissionManager::GetMissionTotalDuration() const
{
	if(CurrentMission == nullptr)
	{
		return 0.0f;
	}

	return CurrentMission->GetMinigameTotalDuration();
}

void UMissionManager::RequestMission(EMissionUnique MissionUnique)
{
	if(IsMissionRequest() == false)
	{
		UE_LOG(LogTemp, Log, TEXT("## MissionManager ## RequestMission ## Warning : Mission Already In Progress ## MissionUnique : %s"), *UEnum::GetValueAsString(MissionUnique));
		return;
	}

	if(MissionFactory != nullptr)
	{
		CurrentMission = MissionFactory->CreateMission(this, MissionUnique);
		if(CurrentMission != nullptr)
		{
			CurrentMission->OnMissionStateChanged.AddDynamic(this, &UMissionManager::OnMissionStateChanged);

			CurrentMission->Initialize();
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("## MissionManager ## RequestMission ## Mission Factory Not Initialized ## MissionUnique : %s"), *UEnum::GetValueAsString(MissionUnique));
	}
}

void UMissionManager::ClearCurrentMission()
{
	if(CurrentMission != nullptr)
	{
		CurrentMission->OnMissionStateChanged.RemoveDynamic(this, &UMissionManager::OnMissionStateChanged);

		CurrentMission = nullptr;
	}

	AMissionSystemCharacter* PlayerCharacter = GetPlayerCharacter();
	if(PlayerCharacter != nullptr)
	{
		PlayerCharacter->ResetPlayer();
	}

	if(CurrentMissionNPC != nullptr)
	{
		CurrentMissionNPC->SetActorHiddenInGame(false);
		CurrentMissionNPC->SetActorEnableCollision(true);
		CurrentMissionNPC = nullptr;
	}

	HideMainMissionWidget();
}

void UMissionManager::BeginMission(EMissionUnique MissionUnique, ANPC* InNPC)
{
	if(UIManager == nullptr)
	{
		return;
	}

	UMainMissionWidget* MainMissionWidget = UIManager->GetUI<UMainMissionWidget>(EUIType::MainMission);
	if(MainMissionWidget == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## MissionManager ## BeginMission ## Error : MainMissionWidget Not Found ## MissionUnique : %s"), *UEnum::GetValueAsString(MissionUnique));
		return;
	}

	if(CurrentMission != nullptr)
	{
		return;
	}

	CurrentMissionNPC = InNPC;

	SetUICursorMode(true);
	MainMissionWidget->OnMissionButtonAction.AddUniqueDynamic(this, &UMissionManager::OnMissionButtonAction);
	MainMissionWidget->Show();
	RequestMission(MissionUnique);
}

void UMissionManager::CancelMission()
{
	if(CurrentMission != nullptr && CurrentMission->GetMissionState() == EMissionState::Ready)
	{
		UE_LOG(LogTemp, Log, TEXT("## MissionManager ## CancelMission ## Mission : %s"), *CurrentMission->GetClass()->GetName());

		CurrentMission->DisagreeMission();

		ClearCurrentMission();
	}
	else
	{
		HideMainMissionWidget();
	}
}

void UMissionManager::HideMainMissionWidget()
{
	SetUICursorMode(false);

	if(UIManager == nullptr)
	{
		return;
	}

	UMainMissionWidget* MainMissionWidget = UIManager->GetUI<UMainMissionWidget>(EUIType::MainMission);
	if(MainMissionWidget != nullptr)
	{
		MainMissionWidget->OnMissionButtonAction.RemoveDynamic(this, &UMissionManager::OnMissionButtonAction);
		MainMissionWidget->Hide();
	}
}

void UMissionManager::ShowMissionResultWidget(EMissionState NewState)
{
	if(UIManager == nullptr)
	{
		return;
	}

	UMissionResultWidget* MissionResultWidget = UIManager->GetUI<UMissionResultWidget>(EUIType::MissionResult);
	if(MissionResultWidget == nullptr)
	{
		return;
	}

	SetUICursorMode(true);

	MissionResultWidget->OnConfirmed.AddUniqueDynamic(this, &UMissionManager::OnMissionResultConfirmed);
	MissionResultWidget->SetResultState(NewState);
	MissionResultWidget->Show();
}

void UMissionManager::HideMissionResultWidget()
{
	if(UIManager == nullptr)
	{
		return;
	}

	UMissionResultWidget* MissionResultWidget = UIManager->GetUI<UMissionResultWidget>(EUIType::MissionResult);
	if(MissionResultWidget != nullptr)
	{
		MissionResultWidget->OnConfirmed.RemoveDynamic(this, &UMissionManager::OnMissionResultConfirmed);
		MissionResultWidget->Hide();
	}
}

void UMissionManager::SetUICursorMode(bool bShow)
{
	APlayerController* PlayerController = GetPlayerController();
	if(PlayerController == nullptr)
	{
		return;
	}

	PlayerController->bShowMouseCursor = bShow;
	PlayerController->SetIgnoreLookInput(bShow);

	PlayerController->SetIgnoreMoveInput(bShow);

	UE_LOG(LogTemp, Log, TEXT("## MissionManager ## SetUICursorMode ## bShow : %s"), *LexToString(bShow));
}

void UMissionManager::OnMissionButtonAction(EMissionButtonAction Action)
{
	if(CurrentMission == nullptr)
	{
		return;
	}

	if(CurrentMission->GetMissionState() != EMissionState::Ready)
	{
		return;
	}

	switch (Action)
	{
		case EMissionButtonAction::Left:
			{
				AMissionSystemCharacter* PlayerCharacter = GetPlayerCharacter();
				if(PlayerCharacter != nullptr)
				{
					PlayerCharacter->SetPlayMode(ECharacterPlayMode::DefenseMode);
				}

				CurrentMission->AgreeMission(PlayerCharacter);

				if(CurrentMissionNPC != nullptr)
				{
					CurrentMissionNPC->SetActorHiddenInGame(true);
					CurrentMissionNPC->SetActorEnableCollision(false);
				}

				if(UIManager != nullptr)
				{
					UIManager->SetDefenseHUDVisible(true);
				}

				HideMainMissionWidget();
			}
			break;
		case EMissionButtonAction::Right:
			{
				CancelMission();
			}
			break;
	}
}

void UMissionManager::OnMissionResultConfirmed()
{
	HideMissionResultWidget();

	ClearCurrentMission();
}

void UMissionManager::OnMissionStateChanged(EMissionState NewState)
{
	switch (NewState)
	{
		case EMissionState::Ready:
		case EMissionState::InProgress:
			{
				if(UIManager != nullptr)
				{
					UMainMissionWidget* MainMissionWidget = UIManager->GetUI<UMainMissionWidget>(EUIType::MainMission);
					if(MainMissionWidget != nullptr)
					{
						MainMissionWidget->SetWidgetState(NewState);
					}
				}
			}
			break;
		case EMissionState::Succeeded:
		case EMissionState::Failed:
			{
				if(UIManager != nullptr)
				{
					UIManager->SetDefenseHUDVisible(false);
				}

				ShowMissionResultWidget(NewState);
			}
			break;
		default:
			{
			}
			break;
	}

	OnAnyMissionStateChanged.Broadcast(NewState);
}

bool UMissionManager::IsMissionRequest()
{
	return CurrentMission == nullptr;
}

AMissionSystemCharacter* UMissionManager::GetPlayerCharacter() const
{
	APlayerController* PlayerController = GetPlayerController();
	if(PlayerController == nullptr)
	{
		return nullptr;
	}

	return Cast<AMissionSystemCharacter>(PlayerController->GetPawn());
}

APlayerController* UMissionManager::GetPlayerController() const
{
	const UWorld* World = GetWorld();
	if(World == nullptr)
	{
		return nullptr;
	}

	return World->GetFirstPlayerController();
}
