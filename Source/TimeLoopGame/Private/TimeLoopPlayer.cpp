#include "TimeLoopPlayer.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"


ATimeLoopPlayer::ATimeLoopPlayer()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATimeLoopPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsRecording)
	{
		ElapsedTime += DeltaSeconds;

		FActionRecord Record;
		Record.TimeStamp = ElapsedTime;
		Record.Location = GetActorLocation();
		Record.Rotation = GetActorRotation();
		Record.bIsAttacking = false; // Set during Attack()
		RecordedActions.Add(Record);
	}
}

void ATimeLoopPlayer::MoveForward(float Value)
{
	AddMovementInput(GetActorForwardVector(), Value);
}

void ATimeLoopPlayer::MoveRight(float Value)
{
	AddMovementInput(GetActorRightVector(), Value);
}

void ATimeLoopPlayer::Attack()
{
	if (bIsRecording)
	{
		if (RecordedActions.Num() > 0)
			RecordedActions.Last().bIsAttacking = true;
	}
	UE_LOG(LogTemp, Warning, TEXT("Player Attacked"));
}

void ATimeLoopPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &ATimeLoopPlayer::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ATimeLoopPlayer::MoveRight);
	PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &ATimeLoopPlayer::Attack);
}
