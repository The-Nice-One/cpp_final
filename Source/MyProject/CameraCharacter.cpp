// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "CloseLaptop.h"
#include <cstdlib>
#include "Kismet/GameplayStatics.h"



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
     studentcurious1 = 30+rand()%50;
     studentcurious2 = 30 + rand() % 50;
     teachercurious = 30 + rand() % 50;
     dend = 1000 + rand() % 900;
     dend1 = 1000 + rand() % 900;

     origin = teacher->GetActorLocation();
}

// dev.epicgames.com/documentation/unreal-engine/load-and-unload-levels-with-cplusplus?application_version=4.27&lang=en-US
void ACameraCharacter::Restart() {
    if(LevelToLoad != "")
    {
    FLatentActionInfo LatentInfo;
    UGameplayStatics::LoadStreamLevel(this, LevelToLoad, true, true, LatentInfo);
    }
}

// Called every frame
void ACameraCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    //dev.epicgames.com/documentation/unreal-engine/programming-quick-start?application_version=4.27 shout out to deltatime! its the most  useful thing you could ever use in any program
    if (losers1) {
        loserstep += DeltaTime;


    }
    else if (losers2) {
        loserstep += DeltaTime;



    }
    else if (loserteacher) {
        loserstep += DeltaTime;



    }
    else {


        step1 += DeltaTime;
        step2 += DeltaTime;
        step3 += DeltaTime;
        step4 += DeltaTime;
        step5 += DeltaTime;

        // used blueprinttocpp.com/node/aactor/set-actor-location/


        if (step1 >= teachercurious) {
            inchup++;
            if (inchup == 0) {
                step1 = 0;
                teachercurious = 30 + rand() % 50;

                teacher->SetActorLocation(origin);

            }
            else if (inchup == 1) {
                FVector NewLocation;
                teachercurious = 30 + rand() % 50;

                step1 = 0;

            }
            else {
                FVector NewLocation;
                step1 = 0;

                teachercurious = 30 + rand() % 50;


            }
        }

    }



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


 
   // used this dev.epicgames.com/documentation/unreal-engine/input?application_version=4.27
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis("Direction", this, &ACameraCharacter::MoveForward);




    PlayerInputComponent->BindAction("CloseLaptop", IE_Pressed, this, &ACameraCharacter::cloose);
   // PlayerInputComponent->BindAction("CloseLaptop", IE_Released, this, &ACameraCharacter::opeen);
}

// hold down to look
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



//toggle laptop open and closed
void ACameraCharacter::cloose() {
    UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
    opened = !opened;
    if(opened)
    lol->close();
    else
    lol->open();
}

