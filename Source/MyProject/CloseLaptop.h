// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "CloseLaptop.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT_API UCloseLaptop : public UStaticMeshComponent
{
	GENERATED_BODY()
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay();
	FRotator orig = GetRelativeRotation();
public:
		// Called to bind functionality to input
	void open();
	void close();
	
};
