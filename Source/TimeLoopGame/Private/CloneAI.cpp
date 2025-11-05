#include "CloneAI.h"

ACloneAI::ACloneAI()
{
	PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = false;

    // Ensure movement is allowed but AI doesn't try to look around
    //GetCharacterMovement()->bOrientRotationToMovement = false;

}

void ACloneAI::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

    if (ReplayActions.Num() == 0) return;

    PlaybackTime += DeltaSeconds;

    // Find the frame closest to current time
    while (ActionIndex + 1 < ReplayActions.Num() &&
        ReplayActions[ActionIndex + 1].TimeStamp <= PlaybackTime)
    {
        ActionIndex++;
    }

    const FActionRecord& Frame = ReplayActions[ActionIndex];

    SetActorLocation(Frame.Location);
    SetActorRotation(Frame.Rotation);

    if (Frame.bIsAttacking)
    {
        UE_LOG(LogTemp, Warning, TEXT("Clone Attacked"));
        // We will add real attack logic here soon
    }
}
