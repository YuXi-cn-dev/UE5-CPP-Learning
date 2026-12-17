// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "YXSingleDelegateActor.generated.h"

// 单播
// 定义一个"委托类型"：就是个回调函数模板，没有参数，也没有返回值。
// 名字叫 FSingleDelegatePrintLocation，以后可以拿它来声明变量。
DECLARE_DELEGATE(FSingleDelegatePrintLocation)

UCLASS()
class TEST_API AYXSingleDelegateActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AYXSingleDelegateActor();

	//创建调用单播委托函数
	UFUNCTION(BlueprintCallable, Category = "YX")
	void CallLocationActorPrint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//创建打印Actor位置的函数(用于绑定单播委托)
	void PrintLocation();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:

	// 用FSingleDelegatePrintLocationd类型创建一个"委托变量"。
	FSingleDelegatePrintLocation SingleDelegatePrintLocation;
};
