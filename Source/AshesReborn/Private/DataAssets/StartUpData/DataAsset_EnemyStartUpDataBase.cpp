// From 1ABlades.


#include "DataAssets/StartUpData/DataAsset_EnemyStartUpDataBase.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/AREnemyGameplayAbility.h"


void UDataAsset_EnemyStartUpDataBase::GiveToAbilitySystemComponent(UARAbilitySystemComponent* InASCToGive, int32 Applylevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, Applylevel);

	if (!EnemyCombatAbilities.IsEmpty())
	{
		for (const TSubclassOf<UAREnemyGameplayAbility>& AbilityClass : EnemyCombatAbilities)
		{
			if (!AbilityClass) continue;

			FGameplayAbilitySpec AbilitySpec(AbilityClass);
			AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
			AbilitySpec.Level = Applylevel;

			InASCToGive->GiveAbility(AbilitySpec);
		}
	}
}
