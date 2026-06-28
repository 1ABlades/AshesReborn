// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/ARGameplayAbility.h"
#include "AREnemyGameplayAbility.generated.h"

class AAREnemyCharacter;
class UEnemyCombatComponent;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UAREnemyGameplayAbility : public UARGameplayAbility
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "AR|Ability")
	AAREnemyCharacter* GetEnemyCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "AR|Ability")
	UEnemyCombatComponent* GetEnemyCombatComponentFromActorInfo();

private:
	TWeakObjectPtr<AAREnemyCharacter> CachedAREnemyCharacter;
};
