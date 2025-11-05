#pragma once

#include "CoreMinimal.h"
#include "ActionRecorder.generated.h"

USTRUCT(BlueprintType)
struct FActionRecord
{
    GENERATED_BODY()

    UPROPERTY()
    float TimeStamp;

    UPROPERTY()
    FVector Location;

    UPROPERTY()
    FRotator Rotation;

    UPROPERTY()
    bool bIsAttacking;
};

USTRUCT(BlueprintType)
struct FRecordedActionSet
{
    GENERATED_BODY()

    UPROPERTY()
    TArray<FActionRecord> Frames;
};