// Fill out your copyright notice in the Description page of Project Settings.


#include "YXSingleDelegateActor.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AYXSingleDelegateActor::AYXSingleDelegateActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//创建场景组件，将场景组件绑定在根根组件上
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("LocationRoot"));

}

void AYXSingleDelegateActor::CallLocationActorPrint()
{
	// 方式1：先检查有没有绑定函数；只有绑定了才执行
	// IsBound()：判断盒子里有没有装函数（true=有，false=没有）
	if (SingleDelegatePrintLocation.IsBound())
	{
		// Execute()：直接执行绑定的函数
		// 注意：如果没绑定就调 Execute()，程序会断言崩溃，所以前面必须先判断
		SingleDelegatePrintLocation.Execute();
	}

	// 方式2：安全触发写法(一般推测这种写法比较合适)
	// ExecuteIfBound()：内部自带“有没有绑定”的判断
	// 没绑定就什么都不做，不会崩；绑定了就执行绑定的函数
	SingleDelegatePrintLocation.ExecuteIfBound();
}

void AYXSingleDelegateActor::CallLocationActorGet()
{
	// 调用委托，传入字符串参数，接收返回的 FVector
	FVector MyReceivedLocation = SingleDelegateGetLocation.Execute(TEXT("My Single Delegate Actor!"));

	UE_LOG(LogTemp, Warning, TEXT("[MyReceivedLocation]___MyLocation: [%s]"), *MyReceivedLocation.ToString());
}

void AYXSingleDelegateActor::CallLocationActorGetWithPayload()
{
	// 调用带负载数据的委托
	FVector MyReceivedLocation = SingleDelegateGetLocationWithPayload.Execute(TEXT("My Single Delegate Actor!"));

	UE_LOG(LogTemp, Warning, TEXT("[MyReceivedLocation]___MyLocation: [%s]"), *MyReceivedLocation.ToString());
}

// Called when the game starts or when spawned
void AYXSingleDelegateActor::BeginPlay()
{
	Super::BeginPlay();

	// 在场景里找到第一个类型为 AYXSingleDelegateActor的Actor,而this表示以当前对象的所在世界为范围去查找。
	AActor* ActorPtr = UGameplayStatics::GetActorOfClass(this, AYXSingleDelegateActor::StaticClass());

	// 声明一个AYXSingleDelegateActor类型指针，并把找到的Actor安全转换成这个类型。
	AYXSingleDelegateActor* SingleDelegateActorPtr = Cast<AYXSingleDelegateActor>(ActorPtr);

	// 判断转换是否成功
	if (SingleDelegateActorPtr != nullptr)
	{
		// 把当前对象的PrintLocation函数绑定到对方的委托上
		// BindUObject：绑定到一个UObject的成员函数（对象销毁后自动失效，安全）。
		// 注意：&类名::函数名 后面不能带括号 ()，这里传的是“函数地址”，不是调用函数。
		SingleDelegateActorPtr->SingleDelegatePrintLocation.BindUObject(this, &AYXSingleDelegateActor::PrintLocation);

		// 把当前对象的GetLocation函数绑定到对方的委托上
		SingleDelegateActorPtr->SingleDelegateGetLocation.BindUObject(this, &AYXSingleDelegateActor::GetLocation);

		// 定义负载数据初始值
		int32 CurrentHealth = 0;
		int32 CurrentMoney  = 0;

		// 绑定委托并打包负载数据（按值拷贝，保存的是当前的 0、0）
		SingleDelegateActorPtr->SingleDelegateGetLocationWithPayload.BindUObject(this, &AYXSingleDelegateActor::GetLocationWithPayload,CurrentHealth, CurrentMoney);

		// 绑定后改变量，不影响委托里已打包的负载数据
        // 注意:委托内部仍是 0、0
		CurrentHealth = 10;
		CurrentMoney  = 20;
	}
}

void AYXSingleDelegateActor::PrintLocation()
{
	FVector MyLocation = GetActorLocation();

	UE_LOG(LogTemp, Warning, TEXT("[%s]___MyLocation: [%s]"), *FString(__FUNCTION__),*MyLocation.ToString());
}

FVector AYXSingleDelegateActor::GetLocation(FString InStr)
{
	FVector MyLocation = GetActorLocation();

	UE_LOG(LogTemp, Warning, TEXT("[%s]___MyLocation: [%s]"), *InStr, *MyLocation.ToString());

	return MyLocation;
}

FVector AYXSingleDelegateActor::GetLocationWithPayload(FString InStr, int32 Health, int32 Money)
{
	FVector MyLocation = GetActorLocation();

	UE_LOG(LogTemp, Warning, TEXT("[%s]--Health: [%d]--Money: [%d]"), *InStr, Health, Money);

	//测试
	UE_LOG(LogTemp, Warning, TEXT("[%s]--xy: [%d]"), *InStr, xy);

	return FVector();
}

// Called every frame
void AYXSingleDelegateActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

