#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TimeLoopGameMode.generated.h"

class ATimeLoopPlayer;
class ACloneAI;

UCLASS()
class TIMELOOPGAME_API ATimeLoopGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATimeLoopGameMode();

	virtual void BeginPlay() override;

	// Length of one round (in seconds)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeloop")
	float RoundDuration = 10.0f;

	// Starts recording for all players
	UFUNCTION()
	void StartRound();

	// Ends round, stops recording & spawns clones
	UFUNCTION()
	void EndRound();

	UPROPERTY(EditAnywhere, Category = "Timeloop")
	TSubclassOf<ACloneAI> CloneAIClass;

private:
	FTimerHandle RoundTimerHandle;
};
