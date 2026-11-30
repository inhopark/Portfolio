#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Define/UIDefine.h"
#include "UIManager.generated.h"

class UBaseWidget;
class UUIData;

UCLASS()
class MISSIONSYSTEM_API UUIManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

private:

	static constexpr const TCHAR* UIDataPath = TEXT("/Game/DataAsset/UIData.UIData");

	UPROPERTY()
	TObjectPtr<UUIData> UIData = nullptr;

	UPROPERTY()
	TMap<EUIType, TObjectPtr<UBaseWidget>> UIMap;

public:

	virtual void Deinitialize() override;

public:

	using Super::Initialize;

	void Initialize();

	void SetDefenseHUDVisible(bool bVisible);

	template <typename TWidgetClass>
	TWidgetClass* GetUI(EUIType UIType) const;

private:

	void AddUI(APlayerController* OwningPlayer, EUIType UIType, const TSoftClassPtr<UBaseWidget>& WidgetClass);

	void ClearUI();

	APlayerController* GetPlayerController() const;

};// end class

template <typename TWidgetClass>
TWidgetClass* UUIManager::GetUI(EUIType UIType) const
{
	const TObjectPtr<UBaseWidget>* Widget = UIMap.Find(UIType);
	if(Widget == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## GetUI ## Error : UI Not Found ## UIType : %s"), *UEnum::GetValueAsString(UIType));
		return nullptr;
	}

	TWidgetClass* CastedWidget = Cast<TWidgetClass>(Widget->Get());
	if(CastedWidget == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## UIManager ## GetUI ## Error : Type Mismatch ## UIType : %s"), *UEnum::GetValueAsString(UIType));
		return nullptr;
	}

	return CastedWidget;
}
