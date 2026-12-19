#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AlienMonster.generated.h"
UCLASS()
class ALIENMATHWAR_API AAlienMonster : public ACharacter
{
    GENERATED_BODY()
public:
    AAlienMonster();
    virtual void Tick(float DeltaSeconds) override;
    void ReceiveDamage(float Amount);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Monster") float Health = 100.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Monster") float MoveSpeed = 210.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Monster") float AttackRange = 145.f;
private:
    float AttackTimer = 0.f;
};