#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ActionRecorder.h"
#include "TimeLoopGameState.generated.h"

UCLASS()
class TIMELOOPGAME_API ATimeLoopGameState : public AGameStateBase
{
    GENERATED_BODY()

public:

    // Stores each player's recordings
    UPROPERTY(BlueprintReadOnly)
    TMap<FString, FRecordedActionSet> AllRecordings;

    // Called by players to send their final recorded frames to the server
    UFUNCTION()
    void ReceiveRecordingFromPlayer(APlayerState* FromPlayerState, const TArray<FActionRecord>& Frames);

    // Safe access to stored recordings
    UFUNCTION()
    const TArray<FActionRecord>& GetRecordingByPlayerId(const FString& Id);
};
