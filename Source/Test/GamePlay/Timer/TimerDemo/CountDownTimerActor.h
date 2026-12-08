// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/TimerHandle.h"
#include "CountDownTimerActor.generated.h"

UCLASS()
class TEST_API ACountDownTimerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACountDownTimerActor();

	class UTextRenderComponent* CountdownText;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void AdvanceTimer();

	void UpdateTimerDisplay();

	void CountdownHasFinished();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:

	int32 CountDownTimer = 5;

	FTimerHandle CountdownTimerHandle;
};
