// From 1ABlades.


#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "AbilitySystem/Abilities/ARGameplayAbility.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"

void UDataAsset_StartUpDataBase::GiveToAbilitySystemComponent(UARAbilitySystemComponent* InASCToGive, int32 Applylevel)
{
	check(InASCToGive);

	GrantAbilities(ActivateOnGivenAbilities, InASCToGive, Applylevel);	//授予技能
	GrantAbilities(ReactiveAbilities, InASCToGive, Applylevel);

	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& EffectClass : StartUpGameplayEffects)
		{
			if (!EffectClass) continue;

			UGameplayEffect* EffectCDO = EffectClass->GetDefaultObject<UGameplayEffect>();		//获取该类默认对象

			InASCToGive->ApplyGameplayEffectToSelf(
				EffectCDO,
				Applylevel,
				InASCToGive->MakeEffectContext()
			);
		}
	}
}

void UDataAsset_StartUpDataBase::GrantAbilities(const TArray<TSubclassOf<UARGameplayAbility>>& InAbilitiesToGive, UARAbilitySystemComponent* InASCToGive, int32 Applylevel)
{
	if (InAbilitiesToGive.IsEmpty())
	{
		return;
	}

	for (const TSubclassOf<UARGameplayAbility>& Ability : InAbilitiesToGive)
	{
		if (!Ability) continue;

		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();		//触发来源
		AbilitySpec.Level = Applylevel;

		InASCToGive->GiveAbility(AbilitySpec);	//授予技能，将技能类实例化为技能实例Spec，并添加到角色的ASC中
	}
}
