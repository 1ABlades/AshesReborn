// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "ARTypes/AREnumTypes.h"
#include "ARGameplayAbility.generated.h"

class UPawnCombatComponent;
class UARAbilitySystemComponent;

//定义能力的两种激活规则
UENUM(BlueprintType)
enum class EARAbilityActivationPolicy : uint8
{
	OnTriggered,
	OnGiven
};
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UARGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	//~ Begin UGameplayAbility Interface.
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface

	UPROPERTY(EditDefaultsOnly, Category = "AshesRebornAbility")
	EARAbilityActivationPolicy AbilityActivationPolicy = EARAbilityActivationPolicy::OnTriggered;

	UFUNCTION(BlueprintPure, Category = "AshesReborn|Ability")
	UPawnCombatComponent* GetPawnCombatComponentFromActorInfo() const;

	UFUNCTION(BlueprintPure, Category = "AshesReborn|Ability")
	UARAbilitySystemComponent* GetARAbilitySystemComponentFromActorInfo() const;	//获取正在执行该技能的ASC

	//返回已施加的GE句柄
	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle);
	
	UFUNCTION(BlueprintCallable, Category = "AshesReborn|Ability", meta = (DisplayName = "Apply Gameplay Effect Spec Handle To Target Actor", ExpandEnumAsExecs = "OutSuccessType"))
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, EARSuccessType& OutSuccessType);
};
