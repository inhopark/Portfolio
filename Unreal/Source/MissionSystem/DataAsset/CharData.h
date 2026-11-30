#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CharData.generated.h"

USTRUCT(BlueprintType)
struct FCharEntry
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Char")
	TSoftClassPtr<AActor> CharClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Char")
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Char")
	FRotator Rotation = FRotator::ZeroRotator;

};

UCLASS(BlueprintType)
class MISSIONSYSTEM_API UCharData : public UDataAsset
{
	GENERATED_BODY()

private:

	UPROPERTY(EditAnywhere, Category = "Char", meta = (AllowPrivateAccess = "true"))
	FCharEntry Player;

	UPROPERTY(EditAnywhere, Category = "Char", meta = (AllowPrivateAccess = "true"))
	TArray<FCharEntry> NPCList;

public:

	FORCEINLINE const FCharEntry& GetPlayer() const { return Player; }

	FORCEINLINE const TArray<FCharEntry>& GetNPCList() const { return NPCList; }

};// end class
