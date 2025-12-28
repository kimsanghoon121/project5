// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class MYPROJECT5_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void Move();
	void Turn();
	void EventOccur();
	void TriggerEventWithProbability();
	void RandomPlay();
	void PrintEvent();

	FTimerHandle ThreeSecondTimerHandle;
	FTimerHandle ThirtyOneSecondTimerHandle;

	int32 RepetitionsLeft1 = 10;

	float totaldistance = 0;
	float distance = 0;
	int movecount = 0;
	int eventcount = 0;
	float DTime = 0;
};
