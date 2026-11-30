#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PawnData.generated.h"

UCLASS(BlueprintType, Const)
class MISSIONSYSTEM_API UPawnData : public UPrimaryDataAsset
{
	GENERATED_BODY()

private:

	UPROPERTY(EditDefaultsOnly, Category = "Pawn", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<APawn> PawnClass;

public:

	FORCEINLINE TSubclassOf<APawn> GetPawnClass() const { return PawnClass; }

};// end class
