#include "TimeLoopGameMode.h"
#include "TimeLoopPlayer.h"
#include "CloneAI.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ATimeLoopGameMode::ATimeLoopGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATimeLoopGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Start first recording when match begins
	StartRound();
}

void ATimeLoopGameMode::StartRound()
{
	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, ATimeLoopPlayer::StaticClass(), Players);

	for (AActor* PlayerActor : Players)
	{
		if (ATimeLoopPlayer* Player = Cast<ATimeLoopPlayer>(PlayerActor))
		{
			Player->ElapsedTime = 0.0f;
			Player->RecordedActions.Empty();
			Player->bIsRecording = true;
		}
	}

	// End round after duration
	GetWorld()->GetTimerManager().SetTimer(RoundTimerHandle, this, &ATimeLoopGameMode::EndRound, RoundDuration, false);
}

void ATimeLoopGameMode::EndRound()
{
	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, ATimeLoopPlayer::StaticClass(), Players);

	for (AActor* PlayerActor : Players)
	{
		ATimeLoopPlayer* Player = Cast<ATimeLoopPlayer>(PlayerActor);
		if (!Player) continue;

		Player->bIsRecording = false;

		// Spawn clone to replay recorded actions
		FActorSpawnParameters SpawnParams;
		ACloneAI* Clone = GetWorld()->SpawnActor<ACloneAI>(
			CloneAIClass,
			Player->GetActorLocation(),
			Player->GetActorRotation(),
			SpawnParams
		);

		if (Clone)
		{
			Clone->ReplayActions = Player->RecordedActions;
		}
	}

	// Start next loop cycle
	StartRound();
}
