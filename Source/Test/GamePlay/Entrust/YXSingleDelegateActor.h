// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "YXSingleDelegateActor.generated.h"

// 单播
// 定义一个"委托类型"：就是个回调函数模板，没有参数，也没有返回值。
// 名字叫 FSingleDelegatePrintLocation，以后可以拿它来声明变量。
DECLARE_DELEGATE(FSingleDelegatePrintLocation)

// 声明一个“有返回值、一个参数”的单播委托: 返回类型为FVector，参数类型为FString
DECLARE_DELEGATE_RetVal_OneParam(FVector, FSingleDelegateGetLocation,FString)

UCLASS()
class TEST_API AYXSingleDelegateActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AYXSingleDelegateActor();

	//创建调用单播委托函数(无返回值和传入参数的)
	UFUNCTION(BlueprintCallable, Category = "YX")
	void CallLocationActorPrint();

	//创建调用单播委托函数(有返回值和传入参数的)
	UFUNCTION(BlueprintCallable, Category = "YX")
	void CallLocationActorGet();

	//创建调用带负载数据的单播委托函数
	UFUNCTION(BlueprintCallable, Category = "YX")
	void CallLocationActorGetWithPayload();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//创建打印Actor位置的函数(用于绑定单播委托)
	void PrintLocation();

	//创建获取Actor位置的函数(用于绑定单播委托(有返回值和传入参数的))
	FVector GetLocation(FString InStr);

	// 创建带负载的绑定函数：InStr为委托参数，Health/Money为绑定时追加的负载数据
	FVector GetLocationWithPayload(FString InStr,int32 Health,int32 Money);

	//测试
	int32 xy = 1;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:

	// 定义一个FSingleDelegatePrintLocationd(无返回值和无传入参数)类型的单播委托变量。
	FSingleDelegatePrintLocation SingleDelegatePrintLocation;

	// 定义一个FSingleDelegateGetLocation(有返回值和传入参数的)类型的单播委托变量。
	FSingleDelegateGetLocation   SingleDelegateGetLocation;

	// 定义一个单播委托变量（带负载数据）: 绑定函数返回FVector、接收FString，绑定时可额外携带负载数据
	FSingleDelegateGetLocation   SingleDelegateGetLocationWithPayload;
};
