#include "AlienMathWarGameMode.h"
#include "AlienMathWarCharacter.h"
AAlienMathWarGameMode::AAlienMathWarGameMode()
{
    DefaultPawnClass = AAlienMathWarCharacter::StaticClass();
}