#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Define/UIDefine.h"
#include "UIData.generated.h"

class UBaseWidget;

USTRUCT(BlueprintType)
struct FUIEntry
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	EUIType Type = EUIType::MainMission;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSoftClassPtr<UBaseWidget> WidgetClass;

};

UCLASS(BlueprintType)
class MISSIONSYSTEM_API UUIData : public UDataAsset
{
	GENERATED_BODY()

private:

	UPROPERTY(EditAnywhere, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TArray<FUIEntry> UIList;

public:

	FORCEINLINE const TArray<FUIEntry>& GetUIList() const { return UIList; }

};// end class
