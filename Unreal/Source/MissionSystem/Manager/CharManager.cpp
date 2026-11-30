#include "CharManager.h"
#include "DataAsset/CharData.h"
#include "Character/NPC/NPC.h"
#include "Engine/World.h"

void UCharManager::Deinitialize()
{
	ClearChar();

	Super::Deinitialize();
}

void UCharManager::Initialize()
{
	ClearChar();

	CharData = LoadObject<UCharData>(nullptr, CharDataPath);
	if(CharData == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("## CharManager ## Initialize ## Error : CharData Load Failed ## Path : %s"), CharDataPath);
		return;
	}

	for(const FCharEntry& Entry : CharData->GetNPCList())
	{
		AddNPC(Entry);
	}

	UE_LOG(LogTemp, Log, TEXT("## CharManager ## Initialize ## NPCCount : %d"), NPCList.Num());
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
