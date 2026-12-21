// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "CloseLaptop.generated.h"

// so the binded resources have definition
class UTexture2D;
class UMaterialInstanceDynamic;
class AActor;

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

	bool isWordEditorActive = false;
	bool isLaptopLidOpen = true;

	// stored so pointer fetching happens only at begin
	UMaterialInstanceDynamic* ScreenMID = nullptr;
	int32 ScreenSlotIndex = INDEX_NONE;

	void SetupTabSystem();
public:
		// Called to bind functionality to input
	void open();
	void close();

	bool isAIChatOpen = true;

	FName ScreenMaterialSlotName = TEXT("Screen");
	FName ScreenTextureParameterName = TEXT("ScreenTexture");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laptop|Screen")
	AActor* ChatBoxActor = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laptop|Screen")
	UTexture2D* AI_Chat_Texture = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laptop|Screen")
	UTexture2D* Word_Editor_Texture = nullptr;

	void SetScreenTexture(UTexture2D* NewTexture);
	void switchTab();
	void setChatBoxVisibility(bool shown);
};
