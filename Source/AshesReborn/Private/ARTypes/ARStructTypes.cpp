// From 1ABlades.


#include "ARTypes/ARStructTypes.h"
#include "AbilitySystem/Abilities/ARHeroGameplayAbility.h"


bool FARHeroAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}
