// From 1ABlades.


#include "AbilitySystem/Abilities/AREnemyGameplayAbility.h"
#include "Characters/AREnemyCharacter.h"

AAREnemyCharacter* UAREnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
    if (!CachedAREnemyCharacter.IsValid())
    {
        CachedAREnemyCharacter = Cast<AAREnemyCharacter>(CurrentActorInfo->AvatarActor);
    }
    return CachedAREnemyCharacter.IsValid()? CachedAREnemyCharacter.Get() : nullptr;
}

UEnemyCombatComponent* UAREnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
    return GetEnemyCharacterFromActorInfo()->GetEnemyCombatComponent();
}
