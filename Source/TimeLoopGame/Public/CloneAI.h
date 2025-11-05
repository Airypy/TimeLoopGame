#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ActionRecorder.h"
#include "CloneAI.generated.h"

UCLASS()
class ACloneAI : public ACharacter
{
	GENERATED_BODY()

public:
	ACloneAI();
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY()
	TArray<FActionRecord> ReplayActions;

	float PlaybackTime;
	int32 ActionIndex;
};
