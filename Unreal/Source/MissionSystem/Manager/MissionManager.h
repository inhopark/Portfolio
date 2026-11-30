#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Define/MissionDefine.h"
#include "Mission/BaseMission.h"
#include "MissionManager.generated.h"

UCLASS()
class MISSIONSYSTEM_API UMissionManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

private:

	UPROPERTY()
	class UMissionFactory* MissionFactory = nullptr;

	UPROPERTY()
	class UBaseMission* CurrentMission = nullptr;

	UPROPERTY()
	class UUIManager* UIManager = nullptr;

	UPROPERTY()
	class UCharManager* CharManager = nullptr;

	UPROPERTY()
	class ANPC* CurrentMissionNPC = nullptr;

public:

	UPROPERTY()
	FOnMissionStateChanged OnAnyMissionStateChanged;

public:

	using Super::Initialize;

	void Initialize();

public:

	void FailCurrentMission();

	FORCEINLINE UBaseMission* GetCurrentMission() const { return CurrentMission; }

	float GetMissionRemainingTime() const;

	float GetMissionTotalDuration() const;

private:

	void RequestMission(EMissionUnique MissionUnique);

	void ClearCurrentMission();

public:

	void ShowMainMissionWidget(EMissionUnique MissionUnique, class ANPC* InNPC = nullptr);

	void HideMainMissionWidget();

private:

	void ShowMissionResultWidget(EMissionState NewState);

	void HideMissionResultWidget();

	void SetUICursorMode(bool bShow);

public:

	UFUNCTION()
	void OnMissionButtonAction(EMissionButtonAction Action);

	UFUNCTION()
	void OnMissionResultConfirmed();

private:

	UFUNCTION()
	void OnMissionStateChanged(EMissionState NewState);

private:

	bool IsMissionRequest();

	class AMissionSystemCharacter* GetPlayerCharacter() const;
	class APlayerController* GetPlayerController() const;

};// end class
