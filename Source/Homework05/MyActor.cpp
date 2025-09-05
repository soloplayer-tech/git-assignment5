// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PreviousLocation = FVector2D(0, 0); // 시작점 (0, 0) 설정
	CurrentLocation = FVector2D(0, 0); // 시작점 (0, 0) 설정
	TotalDistance = 0.f; // float형이니까 0.f
	TotalEventCount = 0; // int32형이니까 0
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	// 시작
	UE_LOG(LogTemp, Warning, TEXT("initial Location: (%f, %f)"), CurrentLocation.X, CurrentLocation.Y);
	Move(10, 50); // 여기서 얼마나 이동할지, 이벤트 확률은 몇프로로 설정 할지 다 가능

}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

int32 AMyActor::Step()
{
	return FMath::RandRange(0, 1); // 0 혹은 1을 랜덤으로 반환
}

void AMyActor::Move(int32 MoveCount, float Probability)
{
	// Step은 Move내에서 부르겠음 !
	// 반복문을 통해서 계속 움직여라!
	for (int32 i = 0; i < MoveCount; i++)
	{
		//CurrentLocation 이 친구가 점진적으로 이동을 해야함 !
		//예를 들어 현재 좌표가(x1, y1)이라면 다음 좌표는(x1 + step 함수의 리턴값, y1 + step함수의 리턴 값) 입니다.
		PreviousLocation = CurrentLocation; // 이전 위치를 현재 위치로 업데이트
		CurrentLocation.X += Step();
		CurrentLocation.Y += Step();
		TriggerEventWithProbability(Probability);

		// 이동 거리 계산
		float MovedDistance = Distance(CurrentLocation, PreviousLocation);
		TotalDistance += MovedDistance;
		UE_LOG(LogTemp, Warning, TEXT("Step %d Location: (%f, %f), Moved Distance: %f"), i + 1, CurrentLocation.X, CurrentLocation.Y, MovedDistance);
	}

	UE_LOG(LogTemp, Warning, TEXT("Total Distance: %f, Total Event Count: %d"), TotalDistance, TotalEventCount);
}



void AMyActor::TriggerEventWithProbability(float Probability)
{
	// 이 친구는 50% 확률로 이벤트 발생
	// 각 스텝마다 이벤트 발생여부를 출력합니다.
	int32 RandomValue = FMath::RandRange(1, 100);
	// 얘가 이벤트가 당첨이 되었냐 여부를 확인할 수 있는 것은 
	// Probability 값이 50이라고 했을 때, 내가 뽑은 값이 (70) => 낙첨
	// 1 ~ 50 => 당첨, 51 ~ 100 => 낙첨 << 기억하기
	if (RandomValue <= Probability)
	{
		UE_LOG(LogTemp, Warning, TEXT("Event Occurred"));
		++TotalEventCount;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Event Not Occurred"));
	}
}

float AMyActor::Distance(FVector2D second, FVector2D first)
{
	float dx = second.X - first.X;
	float dy = second.Y - first.Y;
	// Square Root(Sqrt) = 제곱근, Square = 제곱
	return FMath::Sqrt(FMath::Square(dx) + FMath::Square(dy));
}