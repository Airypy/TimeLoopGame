#include "TimeLoopGameState.h"
#include "GameFramework/PlayerState.h"

void ATimeLoopGameState::ReceiveRecordingFromPlayer(APlayerState* FromPlayerState, const TArray<FActionRecord>& Frames)
{
    if (!FromPlayerState) return;

    FString PlayerID = FromPlayerState->GetPlayerName();

    FRecordedActionSet& Set = AllRecordings.FindOrAdd(PlayerID);
    Set.Frames = Frames;
}

const TArray<FActionRecord>& ATimeLoopGameState::GetRecordingByPlayerId(const FString& Id)
{
    return AllRecordings.FindOrAdd(Id).Frames;
}
