// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "DataAsset_EnemyStartUpDataBase.generated.h"

class UAREnemyGameplayAbility;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UDataAsset_EnemyStartUpDataBase : public UDataAsset_StartUpDataBase
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UARAbilitySystemComponent* InASCToGive, int32 Applylevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<UAREnemyGameplayAbility>> EnemyCombatAbilities;
};
