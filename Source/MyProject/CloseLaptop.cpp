// Fill out your copyright notice in the Description page of Project Settings.


#include "CloseLaptop.h"



void UCloseLaptop::open() {
	//UE_LOG(LogTemp, Warning, TEXT("open"));	
	SetRelativeRotation(orig);
}
void UCloseLaptop::close() {
	//dev.epicgames.com/documentation/unreal-engine/programming-quick-start?application_version=4.27
	
	//UE_LOG(LogTemp, Warning, TEXT("close"));
	FRotator NewRotation = GetRelativeRotation();
	NewRotation.Pitch = 270;
	SetRelativeRotation(NewRotation);
}

void UCloseLaptop::BeginPlay()
{
	Super::BeginPlay();
	//close();
}