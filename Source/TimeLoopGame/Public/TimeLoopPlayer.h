
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ActionRecorder.h"
#include "TimeLoopPlayer.generated.h"

UCLASS()
class ATimeLoopPlayer : public ACharacter
{
	GENERATED_BODY()

public:
	ATimeLoopPlayer();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void Attack();

	UPROPERTY()
	TArray<FActionRecord> RecordedActions;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsRecording = false;

	UPROPERTY()
	float ElapsedTime = 0.0f;
};
