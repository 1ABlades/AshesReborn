// From 1ABlades.


#include "AbilitySystem/Abilities/ARHeroGameplayAbility.h"
#include "Characters/HeroCharacter.h"
#include "Controllers/HeroController.h"
#include "Components/Combat/HeroCombatComponent.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "AshesRebornGameplayTag.h"


AHeroCharacter* UARHeroGameplayAbility::GetHeroCharacterFromActorInfo()
{
	if (!CachedHeroCharacter.IsValid())
	{
		CachedHeroCharacter = Cast<AHeroCharacter>(CurrentActorInfo->AvatarActor);
	}

	return CachedHeroCharacter.IsValid()? CachedHeroCharacter.Get() : nullptr;
}

AHeroController* UARHeroGameplayAbility::GetHeroControllerFromActorInfo()
{
	if (!CachedHeroController.IsValid())
	{
		CachedHeroController = Cast<AHeroController>(CurrentActorInfo->PlayerController);
	}

	return CachedHeroController.IsValid()? CachedHeroController.Get() : nullptr;
}

UHeroCombatComponent* UARHeroGameplayAbility::GetHeroCombatComponentFromActorInfo()
{
	return GetHeroCharacterFromActorInfo()->GetHeroCombatComponent();
}

FGameplayEffectSpecHandle UARHeroGameplayAbility::MakeHeroDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCount)
{
	check(EffectClass);

	FGameplayEffectContextHandle ContextHandle = GetARAbilitySystemComponentFromActorInfo()->MakeEffectContext();
	ContextHandle.SetAbility(this);
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle EffectSpecHandle = GetARAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(
		EffectClass,
		GetAbilityLevel(),
		ContextHandle
	);	//创建可发送的GEspec(实例)  返回的是spechandle(句柄)

	EffectSpecHandle.Data->SetSetByCallerMagnitude(
		AshesRebornGameplayTags::Shared_SetByCaller_BaseDamage,
		InWeaponBaseDamage
	);	//赋值：键为GameplayTag，值为InWeaponBaseDamage 存储基础伤害

	if (InCurrentAttackTypeTag.IsValid())
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(InCurrentAttackTypeTag, InUsedComboCount);	//存储轻攻击和重攻击伤害
	}
	return EffectSpecHandle;
}
