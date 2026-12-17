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

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	//创建倒计时函数
	void AdvanceTimer();

	//更新时间文本
	void UpdateTimerDisplay();

    // 当倒计时结束时打印文字
	// BlueprintNativeEvent -> 声明“可在蓝图中覆写一个函数”——
    // C++ 提供默认实现（见 _Implementation），蓝图可以覆写它。
	UFUNCTION(BlueprintNativeEvent)
	void CountdownHasFinished();

	// 清空倒计时文本函数
	void ClearCountdownText();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:

	// 倒计时时间
	UPROPERTY(EditAnywhere)
	int32 CountDownTimer = 5;

	// 倒计时时间句柄
	FTimerHandle CountdownTimerHandle;

	// 清除文本时间句柄
	FTimerHandle ClearTextTimerHandle;
};
