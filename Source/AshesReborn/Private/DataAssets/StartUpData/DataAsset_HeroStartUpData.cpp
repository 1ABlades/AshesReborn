// From 1ABlades.


#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"
#include "AbilitySystem/Abilities/ARHeroGameplayAbility.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"


void UDataAsset_HeroStartUpData::GiveToAbilitySystemComponent(UARAbilitySystemComponent* InASCToGive, int32 Applylevel)
{
    Super::GiveToAbilitySystemComponent(InASCToGive, Applylevel);

    for (const FARHeroAbilitySet& AbilitySet : HeroStartUpAbilitySets)
    {
        if (!AbilitySet.IsValid()) continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
        AbilitySpec.Level = Applylevel;
        AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);      //正在运行的技能实例临时拥有的标签

        InASCToGive->GiveAbility(AbilitySpec);
    }
}
