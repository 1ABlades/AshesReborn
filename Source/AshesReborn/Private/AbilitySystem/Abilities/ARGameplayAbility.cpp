// From 1ABlades.


#include "AbilitySystem/Abilities/ARGameplayAbility.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "Components/Combat/PawnCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"

void UARGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (AbilityActivationPolicy == EARAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);	//主动触发技能激活
		}
		
	}
}		

void UARGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (AbilityActivationPolicy == EARAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);	//移除技能实例
		}
	}
}

UPawnCombatComponent* UARGameplayAbility::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();		//findcomponent会遍历组件，这里actor只有一个herocombatcomponet继承自pawncombatcomponent所以只会返回一个
}

UARAbilitySystemComponent* UARGameplayAbility::GetARAbilitySystemComponentFromActorInfo() const
{
	return Cast<UARAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}

FActiveGameplayEffectHandle UARGameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);	//获取目标ASC

	check(TargetASC && InSpecHandle.IsValid());

	return GetARAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(			//应用GE
		*InSpecHandle.Data,
		TargetASC
	);
}

FActiveGameplayEffectHandle UARGameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, EARSuccessType& OutSuccessType)
{
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = NativeApplyEffectSpecHandleToTarget(TargetActor, InSpecHandle);

	//判断GE是否成功施加到目标上
	OutSuccessType = ActiveGameplayEffectHandle.WasSuccessfullyApplied() ? EARSuccessType::Successful : EARSuccessType::Failed;

	return ActiveGameplayEffectHandle;
}
