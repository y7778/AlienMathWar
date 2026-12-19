#include "AlienMonster.h"
#include "AlienMathWarCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
AAlienMonster::AAlienMonster() { PrimaryActorTick.bCanEverTick = true; GetCharacterMovement()->MaxWalkSpeed = MoveSpeed; }
void AAlienMonster::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* Player = Cast<AAlienMathWarCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player) return;
    const FVector Delta = Player->GetActorLocation() - GetActorLocation();
    if (Delta.Size() > AttackRange) AddMovementInput(Delta.GetSafeNormal(), 1.f);
    else { AttackTimer -= Dt; if (AttackTimer <= 0.f) { AttackTimer = 1.25f; UGameplayStatics::ApplyDamage(Player, 8.f, nullptr, this, nullptr); if (GEngine) GEngine->AddOnScreenDebugMessage(-1, .8f, FColor::Red, TEXT("MONSTER STRIKE!")); } }
}
void AAlienMonster::ReceiveDamage(float Amount)
{
    Health -= Amount;
    if (Health <= 0.f) { if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Cyan, TEXT("MONSTER ELIMINATED +100 XP")); Destroy(); }
    else if (GEngine) GEngine->AddOnScreenDebugMessage(-1, .7f, FColor::Orange, TEXT("MONSTER HIT"));
}