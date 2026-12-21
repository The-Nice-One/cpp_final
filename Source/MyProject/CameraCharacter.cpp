// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "CloseLaptop.h"
#include <cstdlib>
#include <ctime>
#include "Kismet/GameplayStatics.h"
#include "Components/LocalLightComponent.h"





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
    srand(time(0));




    /*
    UMeshComponent* lol = student1->FindComponentByClass<UMeshComponent>();
    FRotator j = lol->GetRelativeRotation();
    j.Yaw = -90;
    lol->SetRelativeRotation(j);
    */


    UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
    usingai = lol->isAIChatOpen;


    // set random values
     studentcurious1 = 8 + rand()  % 27;
     studentcurious2 = 8 + rand() % 27;
     teachercurious = 1 + rand() % 20;
     dend = 6 + rand() % 2;
     dend1 = 7 + rand() % 1;

     //get starting rotations/ teacher positionn
     originstudent1 = student1->GetActorRotation();
     originstudent2 = student2->GetActorRotation();

     origin = teacher->GetActorLocation();
}

// this fixed it unrealidiot.com/how-to-reload-current-level-in-unreal-engine-4/
void ACameraCharacter::Restart() {

}


// Called every frame
void ACameraCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    
    //waot for 3 seconds and restart
    if (lost) {

        ULocalLightComponent* rofl = light1->FindComponentByClass<ULocalLightComponent>();
        rofl->SetVisibility(true);
        ULocalLightComponent* rofl2 = light2->FindComponentByClass<ULocalLightComponent>();
        rofl2->SetVisibility(true);
        ULocalLightComponent* rofl3 = light3->FindComponentByClass<ULocalLightComponent>();
        rofl3->SetVisibility(true);
        loserstep += DeltaTime;
        if (loserstep >=3) {
            UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()), false);
        }          

    }
    else {
        //dev.epicgames.com/documentation/unreal-engine/programming-quick-start?application_version=4.27 shout out to deltatime! its the most  useful thing you could ever use in any program
        step1 += DeltaTime;
        step2 += DeltaTime;
        step3 += DeltaTime;  
        step7 += DeltaTime*0.4167;
        step8 += DeltaTime*0.60;

        // walking out the class
        if (dstudent1->GetActorLocation().Y<=-1000) {

            step7 = 0;
            FVector walk4 = dstudent1->GetActorLocation();
            walk4.Y += 1000*dend;
            dend = 7 + rand() % 3;
            dstudent1->SetActorRelativeLocation(walk4);
        }
        else {
            FVector walk = dstudent1->GetActorLocation();
            walk.Y -= step7;
            dstudent1->SetActorRelativeLocation(walk);
        }
        // walking out the class
     
        if (dstudent2->GetActorLocation().Y <= -1000) {
            step8 = 0;
            FVector walk3 = dstudent2->GetActorLocation();
            walk3.Y += 1000* dend1;
            dend1 = 7 + rand() % 4;
            dstudent2->SetActorRelativeLocation(walk3);
        }
        else {
            FVector walk2 = dstudent2->GetActorLocation();
            walk2.Y -= step8;
            dstudent2->SetActorRelativeLocation(walk2);
        }
        // the logic for teacher sneaking towards you   
        if (step1 >= teachercurious) {
            step1 = 0;
            if (opened == true || back1 || back2) {
            inchup++;
            }
            if (inchup <= 0) {
                if (opened == true || back1 || back2) {
                    teachercurious = 1 + rand() % 27;
                    teacher->SetActorLocation(origin);
                }
            }
            else if (inchup == 1) {
                // used blueprinttocpp.com/node/aactor/set-actor-location/
                if (opened == true || back1 || back2) {
                    FVector NewLocation = FVector(360.000000, -320.000000, 0.000000);
                    teachercurious = 1 + rand() % 10;
                    teacher->SetActorLocation(NewLocation);
                }
            }
            else if (inchup == 2) {
                if (opened == true || back1 || back2) {
                FVector NewLocation = FVector(440.000000, 210.000000, -80.000000);
                teacher->SetActorLocation(NewLocation);
                }
                // what the heck is that on your laptop !?
                if (usingai && opened ) {
                    lost = true;
                    UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
                    lol->close();
                }
            }
            else {
                inchup -= 3;
            }
        }
        // really? right in front of the teacher?
        if (inchup >= 2 && usingai && opened) {
            lost = true;
            UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
            lol->close();
        }



        // studdent on the other sidee same thing
        if ((step2 >= studentcurious1) && s1) {
            FRotator j = student1->GetActorRotation();
            j.Yaw = -90;
            student1->SetActorRelativeRotation(j);
            s1 = false;
            step4 = 0;
        }
        if (s1 == false) {
            if (usingai && opened) {
                left();
                FRotator j = student1->GetActorRotation();
                j.Yaw = -90;
                student1->SetActorRelativeRotation(j);
                lost = true;

            }
        }
        if ((back1 == true) && s1 == false) {
            step4 += DeltaTime;                
            step2 = 0;
            if (step4 >= 1) {
                studentcurious1 = 8 + rand() % 27;
                student1->SetActorRelativeRotation(originstudent1);
                s1 = true;
                back1 = false;
            }
        }
      


        // student is curious what are you looking at?
        if (step3 >= studentcurious2) {
            FRotator j = student2->GetActorRotation();
            j.Yaw = 90;
            student2->SetActorRelativeRotation(j);
            s2 = false;
            step5 = 0;
        }
        if (s2 == false) {
            if (usingai && opened) {
                //look at the person who caught you
                SetCameraShoulderLocation();
                FRotator j = student2->GetActorRotation();
                j.Yaw = 90;
                student2->SetActorRelativeRotation(j);
                lost = true;
            }
        }
        // scare off the student into mindng there own busines
        if ((back2 == true) && s2 == false) {
            step5 += DeltaTime;                
            step3 = 0;
            if (step5 >= 1) {
                studentcurious2 = 8 + rand() % 27;
                student2->SetActorRelativeRotation(originstudent2);
                s2 = true;
                back2 = false;
            }
        }
  

    }
}



// Called to bind functionality to input
void ACameraCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent); 
   // used this dev.epicgames.com/documentation/unreal-engine/input?application_version=4.27
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis("Direction", this, &ACameraCharacter::MoveForward);
    PlayerInputComponent->BindAction("CloseLaptop", IE_Pressed, this, &ACameraCharacter::cloose);
    PlayerInputComponent->BindAction("SwitchTab", IE_Pressed, this, &ACameraCharacter::switchTab);
   // PlayerInputComponent->BindAction("CloseLaptop", IE_Released, this, &ACameraCharacter::opeen);
}

// hold down left and right to look a other student
void ACameraCharacter::MoveForward(float Value)
{
    if(lost==false){
    if (Value > 0) {
        back2 = true;
        back1 = false;
        SetCameraShoulderLocation();
    }
    else if (Value < 0) {
        back1 = true;
        back2 = false;
        left();
    }
    else {
        // not looking at anyone
        back1 = false;
        back2 = false;
        SetCameraOriginLocation();
    }
    }

}
void ACameraCharacter::SetCameraShoulderLocation()
{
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

// reset camera rotation and location
void ACameraCharacter::SetCameraOriginLocation()
{
    CameraComp->SetRelativeLocation(CameraOriginLocation->GetRelativeLocation());
    CameraComp->SetRelativeRotation(CameraOriginLocation->GetRelativeRotation());
}



//toggle laptop open and closed
void ACameraCharacter::cloose() {
    if (lost == false) {
        UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
        if (opened) {
            lol->close();
            // reset the teachers position
            inchup = -1;
        }
        else {
            lol->open();
        }
        opened = !opened;
    }
}


void ACameraCharacter::switchTab() {
    if (lost == false && opened) {
        UCloseLaptop* lol = hi->FindComponentByClass<UCloseLaptop>();
        lol->switchTab();
        usingai = lol->isAIChatOpen;
    }
}
