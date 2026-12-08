// Fill out your copyright notice in the Description page of Project Settings.


#include "CountDownTimerActor.h"
#include "Components/TextRenderComponent.h"

// Sets default values
ACountDownTimerActor::ACountDownTimerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 创建倒计时文字组件
	CountdownText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("CountdownNumber"));

	// 设置文字的水平对齐方式为“居中对齐”。
	CountdownText->SetHorizontalAlignment(EHTA_Center);

	// 设置文字在“世界空间”中的大小
	CountdownText->SetWorldSize(150.0f);

	RootComponent = CountdownText;
}

// Called when the game starts or when spawned
void ACountDownTimerActor::BeginPlay()
{
	Super::BeginPlay();

	UpdateTimerDisplay();

	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ACountDownTimerActor::AdvanceTimer, true, 1.0f);
}

void ACountDownTimerActor::AdvanceTimer()
{
	--CountDownTimer;

	UpdateTimerDisplay();

	if (CountDownTimer < 1)
	{
		// 倒数完成时，停止定时器，并且在屏幕中输出文字
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		CountdownHasFinished();
	}
}

// Called every frame
void ACountDownTimerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//更新时间文本
void ACountDownTimerActor::UpdateTimerDisplay()
{
	// 把剩余时间显示到 3D 文字组件上
	CountdownText->SetText(FText::FromString(FString::FromInt(FMath::Max(CountDownTimer, 0))));
}

// 当倒计时结束时打印文字
void ACountDownTimerActor::CountdownHasFinished()
{
	if (CountdownText)
	{
		CountdownText->SetText(FText::FromString(TEXT("Go!")));
	}
}
