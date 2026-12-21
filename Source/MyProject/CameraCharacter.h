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

	UPROPERTY(EditAnywhere)
	class AActor* teacher;

	UPROPERTY(EditAnywhere)
	class AActor* student1;

	UPROPERTY(EditAnywhere)
	class AActor* student2;

	UPROPERTY(EditAnywhere)
	class AActor* dstudent1;

	UPROPERTY(EditAnywhere)
	class AActor* dstudent2;

	UPROPERTY(EditAnywhere)
	class AActor* light1;
	UPROPERTY(EditAnywhere)
	class AActor* light2;
	UPROPERTY(EditAnywhere)
	class AActor* light3;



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
	void cloose();
	void switchTab();
	void MoveForward(float Value);
	bool opened = true;
	bool usingai = false;
	void Restart();
	bool lost = false;

	

	// lerp values for the movement like 'foxy' from five nights at freddies 1 and for teleporting the teacher
	float step1 = 0;
	float step2 = 0;
	float step3 = 0;
	float step4 = 0;
	float step5 = 0;
	float step7 = 0;
	float step8 = 0;
	float loserstep = 0;


	// the times they start wondering what the heck you are looking at on your laptop
	int studentcurious1;
	FRotator originstudent1;
	bool s1 = true;
	bool back1 = false;
	int studentcurious2;
	FRotator originstudent2;
	bool back2 = false;
	bool s2 = true;
	int teachercurious;
	FVector origin;
	int inchup = 0;

	//set distraction distance
	int dend;
	int dend1;

	// Sets the CameraComp’s relative location to the CameraOriginLocation arrow component
	void SetCameraOriginLocation();
};
