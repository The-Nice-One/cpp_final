// Fill out your copyright notice in the Description page of Project Settings.


#include "CloseLaptop.h"



void UCloseLaptop::open() {
	//UE_LOG(LogTemp, Warning, TEXT("open"));	
	SetRelativeRotation(orig);
	isLaptopLidOpen = true;
	if (!isWordEditorActive) {
		setChatBoxVisibility(true);
	}
}
void UCloseLaptop::close() {
	//dev.epicgames.com/documentation/unreal-engine/programming-quick-start?application_version=4.27
	
	//UE_LOG(LogTemp, Warning, TEXT("close"));
	FRotator NewRotation = GetRelativeRotation();
	NewRotation.Pitch = 270;
	SetRelativeRotation(NewRotation);
	setChatBoxVisibility(false);
	isLaptopLidOpen = false;
}

void UCloseLaptop::BeginPlay()
{
	Super::BeginPlay();
	SetupTabSystem();
	//close();
}

void UCloseLaptop::SetupTabSystem()
{
	ScreenSlotIndex = GetMaterialIndex(ScreenMaterialSlotName);
	UMaterialInterface* CurrentMat = GetMaterial(ScreenSlotIndex);

	// replace the static material index with a dynamic one so we can set a texture
	ScreenMID = CreateDynamicMaterialInstance(ScreenSlotIndex, CurrentMat);
}

 
void UCloseLaptop::SetScreenTexture(UTexture2D* NewTexture)
{
	ScreenMID->SetTextureParameterValue(ScreenTextureParameterName, NewTexture);
}

void UCloseLaptop::setChatBoxVisibility(bool shown) {
	ChatBoxActor->SetActorHiddenInGame(!shown);
	isAIChatOpen = shown;
}

void UCloseLaptop::switchTab()
{
	if (!isLaptopLidOpen) return;
	isWordEditorActive = !isWordEditorActive;
	UTexture2D* TargetTex;
	if (isWordEditorActive) {
		TargetTex = Word_Editor_Texture;
		setChatBoxVisibility(false);
	}
	else {
		TargetTex = AI_Chat_Texture;
		setChatBoxVisibility(true);
	}
	SetScreenTexture(TargetTex);
}