// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerActor.h"

// Sets default values
ATimerActor::ATimerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATimerActor::BeginPlay()
{
	Super::BeginPlay();
	
	// 获取当前世界的定时器管理器（每个世界只有一个，负责调度所有定时任务）。
	FTimerManager& ThisTimerManager = GetWorldTimerManager();

	// 延迟 2 秒后开始，每 1 秒循环执行一次 RepeatingFunction，句柄存入 MyTimerHandle。
	ThisTimerManager.SetTimer(MyTimerHandle, this, &ATimerActor::RepeatingFunction, 1.0f, true, 2.0f);
}

// Called every frame
void ATimerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATimerActor::RepeatingFunction()
{
	if (RepeatingCallsRemaining <= 0)
	{
		// 如果剩余次数已经用完，则停止并清理该定时器。
		GetWorldTimerManager().ClearTimer(MyTimerHandle);// 停止并清理该定时器

		UE_LOG(LogTemp, Warning, TEXT("Timer End!"));
	}
	else
	{
		// 如果还有剩余次数，则计数器次数减一。
		--RepeatingCallsRemaining;

		UE_LOG(LogTemp, Warning, TEXT("Timer Working!  Remained Num : %d  "), RepeatingCallsRemaining);
	}
}

