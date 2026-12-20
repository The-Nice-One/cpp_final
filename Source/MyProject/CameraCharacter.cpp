// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "CloseLaptop.h"

// code adapted from dev.epicgames.com/documentation/unreal-engine/working-with-camera-components?application_version=4.27
// Sets default values
ACameraCharacter::ACameraCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    // Instantiating your class Components
    CameraRShoulderLocation = CreateDefaultSubobject<UArrowComponent>(TEXT("CameraRShoulderLocation"));
    cameraleft = CreateDefaultSubobject<UArrowComponent>(TEXT("Other"));

    CameraOriginLocation = CreateDefaultSubobject<UArrowComponent>(TEXT("CameraOriginLocation"));
    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));

    // Attaching your class Components to the default character’s Skeletal Mesh Component.
    CameraRShoulderLocation->SetupAttachment(GetMesh());
    cameraleft->SetupAttachment(GetMesh());
    CameraOriginLocation->SetupAttachment(GetMesh());
    CameraComp->SetupAttachment(GetMesh());

}

// Called when the game starts or when spawned
void ACameraCharacter::BeginPlay()
{
	Super::BeginPlay();	
}

// Called every frame
void ACameraCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACameraCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent); 
    // look to the right
   // PlayerInputComponent->BindAction("SwitchCamera", IE_Pressed, this, &ACameraCharacter::SetCameraShoulderLocation);
   // PlayerInputComponent->BindAction("SwitchCamera", IE_Released, this, &ACameraCharacter::SetCameraOriginLocation);
    // look to the left
   // PlayerInputComponent->BindAction("LeftCamera", IE_Pressed, this, &ACameraCharacter::left);
   // PlayerInputComponent->BindAction("LeftCamera", IE_Released, this, &ACameraCharacter::SetCameraOriginLocation);


 
   // dev.epicgames.com/documentation/unreal-engine/input?application_version=4.27
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis("Direction", this, &ACameraCharacter::MoveForward);




    PlayerInputComponent->BindAction("CloseLaptop", IE_Pressed, this, &ACameraCharacter::cloose);
    PlayerInputComponent->BindAction("CloseLaptop", IE_Released, this, &ACameraCharacter::opeen);
}

void ACameraCharacter::MoveForward(float Value)
{
    if (Value > 0) {
        SetCameraShoulderLocation();
    }
    else if (Value < 0) {
        left();
    }
    else {
        SetCameraOriginLocation();
    }
    UE_LOG(LogTemp, Warning, TEXT("The float value is: %f"), Value);

}
void ACameraCharacter::SetCameraShoulderLocation()
{
   // CameraComp->SetRelativeLocation(CameraRShoulderLocation->GetRelativeLocation());
    CameraComp->SetRelativeLocation(CameraRShoulderLocation->GetRelativeLocation());
    CameraComp->SetRelativeRotation(CameraRShoulderLocation->GetRelativeRotation());

}

void ACameraCharacter::left()
{
    //float hi = CameraRShoulderLocation->GetRelativeLocation().X;
    //hi *= -1;
   //CameraComp->SetRelativeLocation(FVector(hi, CameraRShoulderLocation->GetRelativeLocation().Y, CameraRShoulderLocation->GetRelativeLocation().Z));
    CameraComp->SetRelativeLocation(cameraleft->GetRelativeLocation());
    CameraComp->SetRelativeRotation(cameraleft->GetRelativeRotation());

}

void ACameraCharacter::SetCameraOriginLocation()
{
    CameraComp->SetRelativeLocation(CameraOriginLocation->GetRelativeLocation());
    CameraComp->SetRelativeRotation(CameraOriginLocation->GetRelativeRotation());

}

void ACameraCharacter::opeen() {
    // helpful forums.unrealengine.com/t/getcomponent-equivalent-of-unity3d-n00b-question/73087/2
    UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
    lol->open();
		
	
}
void ACameraCharacter::cloose() {
    UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
    lol->close();
}

