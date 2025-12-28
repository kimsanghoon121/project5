// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorLocation(FVector(0, 50, 0));

	FVector Actorlocation = GetActorLocation();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Blue, TEXT("Hi"));
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Green, FString::Printf(TEXT("Actor : %s"), *GetName()));
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Green, FString::Printf(TEXT("Actor : %s"), *Actorlocation.ToString()));
	}

	GetWorldTimerManager().SetTimer(ThreeSecondTimerHandle, this, &AMyActor::RandomPlay, 3.0f, true); //3초마다 10회 실행.
	GetWorldTimerManager().SetTimer(ThirtyOneSecondTimerHandle, this, &AMyActor::PrintEvent, 31.0f, false);

}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	/*
	DTime += DeltaTime;
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Black, FString::Printf(TEXT("RunningTime : %f"), DTime));
	}
	*/
}

void AMyActor::Move() //Move함수 정의
{
	int32 RandomValueX = FMath::RandRange(-100, 100);
	int32 RandomValueY = FMath::RandRange(-100, 100);
	int32 RandomValueZ = FMath::RandRange(0, 100); //계속 땅을 뚫고 내려가서 0~100으로 설정
	SetActorLocation(FVector(RandomValueX, RandomValueY, RandomValueZ));

	FVector Actorlocation = GetActorLocation();
	movecount++;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Green, FString::Printf(TEXT("Actor : %s"), *Actorlocation.ToString()));
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Red, FString::Printf(TEXT("Movecount : %d"), movecount));
	}

	TriggerEventWithProbability(); // 이동 했을 시, Event 발생 함수 실행
}

void AMyActor::Turn() //Turn함수 정의
{
	SetActorRotation(FRotator(100.f, 100.f, 100.f));

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Blue, TEXT("The actor is spinning")); //도는게 잘안보여서 문구 추가.
	}
}

void AMyActor::RandomPlay() //Move함수나 Turn함수가 랜덤하게 실행되는 함수.
{
	int32 Random = FMath::RandRange(1, 2);

	if (Random == 1)
	{
		Move();
	}
	else
	{
		Turn();
	}

	RepetitionsLeft1--; //10회 실행하기 위해서 헤더파일에 이 값을 10으로 초기화했음.

	if (RepetitionsLeft1 <= 0)
	{
		GetWorldTimerManager().ClearTimer(ThreeSecondTimerHandle);
		//UE_LOG(LogTemp, Warning, TEXT("Timer cleared after 10 repetitions."));
	}
}


void AMyActor::EventOccur() // 어떤 이벤트가 발생하는지 구현한 함수.
{
	int32 RandomEvent = FMath::RandRange(1, 3);
	if (RandomEvent == 1)
	{
		SetActorRotation(FRotator(100.f, 0, 0)); // FRotator함수 Y축을 기준으로 회전.
	}
	else if (RandomEvent == 2) 
	{
		SetActorRotation(FRotator(0, 100.f, 0)); // FRotator함수 Z축을 기준으로 회전.
	}
	else
	{
		SetActorRotation(FRotator(0, 0, 100.f)); // FRotator함수 X축을 기준으로 회전.
	}
}

void AMyActor::TriggerEventWithProbability() //이벤트를 랜덤하게 발생하게 하기 위한 함수.
{
	int32 RandomValue = FMath::RandRange(1, 100); 
	if (RandomValue <= 50) //50프로로 발생해야 하므로. 애초에 함수 매개변수를 쓴다면 TriggerEventWithProbability(50)으로 실행해도 됨.
	{
		UE_LOG(LogTemp, Log, TEXT("Event Triggered!"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Yellow, TEXT("Event Triggered!"));
		}
		EventOccur();
		eventcount++; 
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Event Not Triggered"));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Yellow, TEXT("Event Not Triggered!"));
		}
	}
}

void AMyActor::PrintEvent() // 이벤트카운트 출력하기 위한 함수.
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 30.0f, FColor::Black, FString::Printf(TEXT("Eventcount : %d"), eventcount));
	}
}