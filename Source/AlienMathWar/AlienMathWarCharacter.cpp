#include "AlienMathWarCharacter.h"
#include "AlienMonster.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
AAlienMathWarCharacter::AAlienMathWarCharacter()
{
    CameraBoom=CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom")); CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength=420.f; CameraBoom->bUsePawnControlRotation=true;
    FollowCamera=CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera")); FollowCamera->SetupAttachment(CameraBoom,USpringArmComponent::SocketName);
    bUseControllerRotationYaw=false; GetCharacterMovement()->bOrientRotationToMovement=true; GetCharacterMovement()->RotationRate=FRotator(0,540,0);
}
void AAlienMathWarCharacter::SetupPlayerInputComponent(UInputComponent* P)
{
    Super::SetupPlayerInputComponent(P);
    P->BindAxis("MoveForward",this,&AAlienMathWarCharacter::MoveForward); P->BindAxis("MoveRight",this,&AAlienMathWarCharacter::MoveRight);
    P->BindAxis("Turn",this,&AAlienMathWarCharacter::Turn); P->BindAxis("LookUp",this,&AAlienMathWarCharacter::LookUp);
    P->BindAction("Jump",IE_Pressed,this,&AAlienMathWarCharacter::BeginJump); P->BindAction("Jump",IE_Released,this,&AAlienMathWarCharacter::EndJump);
    P->BindAction("Fire",IE_Pressed,this,&AAlienMathWarCharacter::RequestShot);
    P->BindKey(EKeys::Zero,IE_Pressed,this,&AAlienMathWarCharacter::D0); P->BindKey(EKeys::One,IE_Pressed,this,&AAlienMathWarCharacter::D1);
    P->BindKey(EKeys::Two,IE_Pressed,this,&AAlienMathWarCharacter::D2); P->BindKey(EKeys::Three,IE_Pressed,this,&AAlienMathWarCharacter::D3);
    P->BindKey(EKeys::Four,IE_Pressed,this,&AAlienMathWarCharacter::D4); P->BindKey(EKeys::Five,IE_Pressed,this,&AAlienMathWarCharacter::D5);
    P->BindKey(EKeys::Six,IE_Pressed,this,&AAlienMathWarCharacter::D6); P->BindKey(EKeys::Seven,IE_Pressed,this,&AAlienMathWarCharacter::D7);
    P->BindKey(EKeys::Eight,IE_Pressed,this,&AAlienMathWarCharacter::D8); P->BindKey(EKeys::Nine,IE_Pressed,this,&AAlienMathWarCharacter::D9);
    P->BindKey(EKeys::Enter,IE_Pressed,this,&AAlienMathWarCharacter::SubmitAnswer); P->BindKey(EKeys::BackSpace,IE_Pressed,this,&AAlienMathWarCharacter::ClearAnswer);
}
void AAlienMathWarCharacter::MoveForward(float V){if(Controller&&V)AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::X),V);}
void AAlienMathWarCharacter::MoveRight(float V){if(Controller&&V)AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::Y),V);}
void AAlienMathWarCharacter::Turn(float V){AddControllerYawInput(V);} void AAlienMathWarCharacter::LookUp(float V){AddControllerPitchInput(V);}
void AAlienMathWarCharacter::BeginJump(){Jump();} void AAlienMathWarCharacter::EndJump(){StopJumping();}
void AAlienMathWarCharacter::RequestShot(){if(!bQuestionActive)MakeQuestion();}
void AAlienMathWarCharacter::MakeQuestion()
{
    int32 A=FMath::RandRange(2,12),B=FMath::RandRange(2,12),Op=FMath::RandRange(0,3),X=A,Y=B;
    if(Op==0){Question=FString::Printf(TEXT("%d + %d = ?"),A,B);CorrectAnswer=A+B;}
    else if(Op==1){X=FMath::Max(A,B);Y=FMath::Min(A,B);Question=FString::Printf(TEXT("%d - %d = ?"),X,Y);CorrectAnswer=X-Y;}
    else if(Op==2){Question=FString::Printf(TEXT("%d x %d = ?"),A,B);CorrectAnswer=A*B;}
    else {Question=FString::Printf(TEXT("%d / %d = ?"),A*B,B);CorrectAnswer=A;}
    CurrentAnswer=0;Digits=0;bQuestionActive=true;
    if(GEngine)GEngine->AddOnScreenDebugMessage(701,15,FColor::Cyan,FString::Printf(TEXT("SOLVE TO FIRE: %s  |  type answer, ENTER"),*Question));
}
void AAlienMathWarCharacter::AddDigit(int32 D){if(!bQuestionActive||Digits>=5)return;CurrentAnswer=CurrentAnswer*10+D;++Digits;if(GEngine)GEngine->AddOnScreenDebugMessage(702,15,FColor::White,FString::Printf(TEXT("ANSWER: %d"),CurrentAnswer));}
void AAlienMathWarCharacter::D0(){AddDigit(0);} void AAlienMathWarCharacter::D1(){AddDigit(1);} void AAlienMathWarCharacter::D2(){AddDigit(2);} void AAlienMathWarCharacter::D3(){AddDigit(3);} void AAlienMathWarCharacter::D4(){AddDigit(4);} void AAlienMathWarCharacter::D5(){AddDigit(5);} void AAlienMathWarCharacter::D6(){AddDigit(6);} void AAlienMathWarCharacter::D7(){AddDigit(7);} void AAlienMathWarCharacter::D8(){AddDigit(8);} void AAlienMathWarCharacter::D9(){AddDigit(9);}
void AAlienMathWarCharacter::ClearAnswer(){CurrentAnswer=0;Digits=0;}
void AAlienMathWarCharacter::SubmitAnswer()
{
    if(!bQuestionActive)return;
    if(CurrentAnswer==CorrectAnswer){bQuestionActive=false;if(GEngine)GEngine->AddOnScreenDebugMessage(-1,1.5,FColor::Green,TEXT("CORRECT - PLASMA!"));FireAtTarget();}
    else{CurrentAnswer=0;Digits=0;if(GEngine)GEngine->AddOnScreenDebugMessage(-1,1.5,FColor::Red,TEXT("WRONG ANSWER - TRY AGAIN"));}
}
void AAlienMathWarCharacter::FireAtTarget()
{
    FVector Start;FRotator Rot;Controller->GetPlayerViewPoint(Start,Rot);FHitResult Hit;FCollisionQueryParams Params;Params.AddIgnoredActor(this);
    DrawDebugLine(GetWorld(),Start,Start+Rot.Vector()*WeaponRange,FColor::Cyan,false,.35f,0,2.f);
    if(GetWorld()->LineTraceSingleByChannel(Hit,Start,Start+Rot.Vector()*WeaponRange,ECC_Pawn,Params))
        if(AAlienMonster* M=Cast<AAlienMonster>(Hit.GetActor()))M->ReceiveDamage(WeaponDamage);
}