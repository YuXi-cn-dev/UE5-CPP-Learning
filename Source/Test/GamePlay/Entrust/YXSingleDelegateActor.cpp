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
		// 把当前对象的 PrintLocation 函数绑定到对方的委托上
		// BindUObject：绑定到一个 UObject 的成员函数（对象销毁后自动失效，安全）。
		// 注意：&类名::函数名 后面不能带括号 ()，这里传的是“函数地址”，不是调用函数。
		SingleDelegateActorPtr->SingleDelegatePrintLocation.BindUObject(this, &AYXSingleDelegateActor::PrintLocation);
	}
	
}

void AYXSingleDelegateActor::PrintLocation()
{
	FVector MyLocation = GetActorLocation();

	UE_LOG(LogTemp, Warning, TEXT("[%s]___MyLocation: [%s]"), *FString(__FUNCTION__),*MyLocation.ToString());
}

// Called every frame
void AYXSingleDelegateActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

