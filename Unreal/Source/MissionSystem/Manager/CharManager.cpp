#include "CharManager.h"
#include "DataAsset/CharData.h"
#include "Character/User/MissionSystemCharacter.h"
#include "Character/NPC/NPC.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

void UCharManager::Deinitialize()
{
	ClearChar();

	Super::Deinitialize();
}

void UCharManager::Initialize()
{
	APlayerController* OwningPlayer = GetPlayerController();
	if(OwningPlayer == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## Initialize ## Error : PlayerController Not Found"));
		return;
	}

	ClearChar();

	CharData = LoadObject<UCharData>(nullptr, CharDataPath);
	if(CharData == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## Initialize ## Error : CharData Load Failed ## Path : %s"), CharDataPath);
		return;
	}

	const FCharEntry& PlayerEntry = CharData->GetPlayer();
	AddPlayer(OwningPlayer, PlayerEntry);

	for(const FCharEntry& Entry : CharData->GetNPCList())
	{
		AddNPC(Entry);
	}

	const FString PlayerName = GetNameSafe(Player.Get());
	UE_LOG(LogTemp, Log, TEXT("## CharManager ## Initialize ## Player : %s ## NPCCount : %d"), *PlayerName, NPCList.Num());
}

void UCharManager::AddPlayer(APlayerController* OwningPlayer, const FCharEntry& Entry)
{
	AActor* SpawnedActor = SpawnChar(Entry);
	if(SpawnedActor == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## AddPlayer ## Error : Spawn Failed ## Path : %s"), *Entry.CharClass.ToString());
		return;
	}

	AMissionSystemCharacter* PlayerCharacter = Cast<AMissionSystemCharacter>(SpawnedActor);
	if(PlayerCharacter == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## AddPlayer ## Error : MissionSystemCharacter Not Found ## Path : %s"), *Entry.CharClass.ToString());
		SpawnedActor->Destroy();
		return;
	}

	Player = PlayerCharacter;
	OwningPlayer->Possess(PlayerCharacter);
}

void UCharManager::AddNPC(const FCharEntry& Entry)
{
	AActor* SpawnedActor = SpawnChar(Entry);
	if(SpawnedActor == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## AddNPC ## Error : Spawn Failed ## Path : %s"), *Entry.CharClass.ToString());
		return;
	}

	ANPC* NPC = Cast<ANPC>(SpawnedActor);
	if(NPC == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## AddNPC ## Error : NPC Not Found ## Path : %s"), *Entry.CharClass.ToString());
		SpawnedActor->Destroy();
		return;
	}

	NPCList.Add(NPC);
}

void UCharManager::ClearChar()
{
	AMissionSystemCharacter* PlayerCharacter = Player.Get();
	if(PlayerCharacter != nullptr)
	{
		PlayerCharacter->Destroy();
	}
	Player.Reset();

	for(const TWeakObjectPtr<ANPC>& NPCPtr : NPCList)
	{
		ANPC* NPC = NPCPtr.Get();
		if(NPC != nullptr)
		{
			NPC->Destroy();
		}
	}
	NPCList.Empty();
}

AActor* UCharManager::SpawnChar(const FCharEntry& Entry)
{
	UWorld* World = GetWorld();
	if(World == nullptr)
	{
		return nullptr;
	}

	UClass* CharClass = Entry.CharClass.LoadSynchronous();
	if(CharClass == nullptr)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	return World->SpawnActor<AActor>(CharClass, Entry.Location, Entry.Rotation, SpawnParameters);
}

APlayerController* UCharManager::GetPlayerController() const
{
	const UWorld* World = GetWorld();
	if(World == nullptr)
	{
		return nullptr;
	}

	return World->GetFirstPlayerController();
}
