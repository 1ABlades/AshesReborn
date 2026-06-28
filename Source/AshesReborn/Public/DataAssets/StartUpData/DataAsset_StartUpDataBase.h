// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_StartUpDataBase.generated.h"

class UARGameplayAbility;
class UARAbilitySystemComponent;
class UGameplayEffect;

/**
 * 
 */
UCLASS()
class ASHESREBORN_API UDataAsset_StartUpDataBase : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UARAbilitySystemComponent* InASCToGive, int32 Applylevel = 1);	//赋予能力函数
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UARGameplayAbility>> ActivateOnGivenAbilities;	//激活的能力数组

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UARGameplayAbility>> ReactiveAbilities;	//受到影响后的能力数组

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UGameplayEffect>> StartUpGameplayEffects;	//人物属性的游戏效果数组

	void GrantAbilities(const TArray<TSubclassOf<UARGameplayAbility>>& InAbilitiesToGive, UARAbilitySystemComponent* InASCToGive, int32 Applylevel);
};
