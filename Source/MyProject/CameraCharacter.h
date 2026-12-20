// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CameraCharacter.generated.h"

UCLASS()
class MYPROJECT_API ACameraCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACameraCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:
	// aactors are unreals version of gameobject and i used unproperty to make it shown in inspector  dev.epicgames.com/documentation/unreal-engine/properties?application_version=4.27&lang=en-US
	UPROPERTY(EditAnywhere)
	class AActor* hi;
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Arrow Component for the Camera shoulder viewpoint location
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
		class UArrowComponent* CameraRShoulderLocation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
		class UArrowComponent* cameraleft;

	// Arrow Component for the Camera Origin viewpoint location
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
		class UArrowComponent* CameraOriginLocation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
		class UCameraComponent* CameraComp;


protected:
	void SetCameraShoulderLocation();
	void left();
	void opeen();
	void cloose();
	void MoveForward(float Value);


	// Sets the CameraComp’s relative location to the CameraOriginLocation arrow component
	void SetCameraOriginLocation();
};
