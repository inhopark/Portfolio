#include "UIManager.h"
#include "DataAsset/UIData.h"
#include "UMG/BaseWidget.h"
#include "UMG/HPWidget.h"
#include "UMG/MissionTimerWidget.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

void UUIManager::Deinitialize()
{
	ClearUI();

	Super::Deinitialize();
}

void UUIManager::Initialize()
{
	APlayerController* OwningPlayer = GetPlayerController();
	if(OwningPlayer == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## Initialize ## Error : PlayerController Not Found"));
		return;
	}

	ClearUI();

	UIData = LoadObject<UUIData>(nullptr, UIDataPath);
	if(UIData == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## Initialize ## Error : UIData Load Failed ## Path : %s"), UIDataPath);
		return;
	}

	for(const FUIEntry& Entry : UIData->GetUIList())
	{
		AddUI(OwningPlayer, Entry.Type, Entry.WidgetClass);
	}

	UE_LOG(LogTemp, Log, TEXT("## UIManager ## Initialize ## UICount : %d"), UIMap.Num());
}

void UUIManager::SetDefenseHUDVisible(bool bVisible)
{
	UHPWidget* HPWidget = GetUI<UHPWidget>(EUIType::HP);
	UMissionTimerWidget* MissionTimerWidget = GetUI<UMissionTimerWidget>(EUIType::MissionTimer);
	if(HPWidget == nullptr || MissionTimerWidget == nullptr)
	{
		return;
	}

	if(bVisible == true)
	{
		HPWidget->Show();
		MissionTimerWidget->Show();
	}
	else
	{
		HPWidget->Hide();
		MissionTimerWidget->Hide();
	}

	UE_LOG(LogTemp, Log, TEXT("## UIManager ## SetDefenseHUDVisible ## bVisible : %s"), *LexToString(bVisible));
}

void UUIManager::AddUI(APlayerController* OwningPlayer, EUIType UIType, const TSoftClassPtr<UBaseWidget>& WidgetClass)
{
	if(UIMap.Contains(UIType) == true)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## AddUI ## Error : Duplicate UI ## UIType : %s"), *UEnum::GetValueAsString(UIType));
		return;
	}

	UClass* LoadedClass = WidgetClass.LoadSynchronous();
	if(LoadedClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## AddUI ## Error : Widget Class Load Failed ## UIType : %s ## Path : %s"), *UEnum::GetValueAsString(UIType), *WidgetClass.ToString());
		return;
	}

	UBaseWidget* NewWidget = CreateWidget<UBaseWidget>(OwningPlayer, LoadedClass);
	if(NewWidget == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## AddUI ## Error : Widget Create Failed ## UIType : %s"), *UEnum::GetValueAsString(UIType));
		return;
	}

	NewWidget->AddToViewport(static_cast<int32>(UIType));
	NewWidget->Hide();

	UIMap.Add(UIType, NewWidget);
}

void UUIManager::ClearUI()
{
	for(const TPair<EUIType, TObjectPtr<UBaseWidget>>& Entry : UIMap)
	{
		if(Entry.Value != nullptr)
		{
			Entry.Value->RemoveFromParent();
		}
	}

	UIMap.Empty();
}

APlayerController* UUIManager::GetPlayerController() const
{
	const UWorld* World = GetWorld();
	if(World == nullptr)
	{
		return nullptr;
	}

	return World->GetFirstPlayerController();
}
