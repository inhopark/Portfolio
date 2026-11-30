#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CharManager.generated.h"

struct FCharEntry;
class UCharData;
class AMissionSystemCharacter;
class ANPC;

UCLASS()
class MISSIONSYSTEM_API UCharManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

private:

	static constexpr const TCHAR* CharDataPath = TEXT("/Game/DataAsset/CharData.CharData");

	UPROPERTY()
	TObjectPtr<UCharData> CharData = nullptr;

	TWeakObjectPtr<AMissionSystemCharacter> Player;

	TArray<TWeakObjectPtr<ANPC>> NPCList;

public:

	virtual void Deinitialize() override;

public:

	using Super::Initialize;

	void Initialize();

	FORCEINLINE AMissionSystemCharacter* GetPlayer() const { return Player.Get(); }

	FORCEINLINE const TArray<TWeakObjectPtr<ANPC>>& GetNPCList() const { return NPCList; }

private:

	void AddPlayer(APlayerController* OwningPlayer, const FCharEntry& Entry);

	void AddNPC(const FCharEntry& Entry);

	void ClearChar();

	AActor* SpawnChar(const FCharEntry& Entry);

	APlayerController* GetPlayerController() const;

};// end class
