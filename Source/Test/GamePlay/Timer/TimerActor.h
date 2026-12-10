// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerActor.generated.h"

UCLASS()
class TEST_API ATimerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATimerActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 创建定时器函数
	void RepeatingFunction();

protected:

	// 创建定时器句柄
	FTimerHandle MyTimerHandle;

	// 创建定时器触发次数
	int32 RepeatingCallsRemaining = 3;

};
