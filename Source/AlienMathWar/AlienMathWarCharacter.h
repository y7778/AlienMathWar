#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AlienMathWarCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
UCLASS()
class ALIENMATHWAR_API AAlienMathWarCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AAlienMathWarCharacter();
protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float V); void MoveRight(float V); void Turn(float V); void LookUp(float V);
    void BeginJump(); void EndJump(); void RequestShot(); void AddDigit(int32 D); void SubmitAnswer(); void ClearAnswer(); void MakeQuestion(); void FireAtTarget();
    void D0(); void D1(); void D2(); void D3(); void D4(); void D5(); void D6(); void D7(); void D8(); void D9();
public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") USpringArmComponent* CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") UCameraComponent* FollowCamera;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float WeaponRange = 2200.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat") float WeaponDamage = 45.f;
private:
    int32 CorrectAnswer=0, CurrentAnswer=0, Digits=0;
    bool bQuestionActive=false;
    FString Question;
};