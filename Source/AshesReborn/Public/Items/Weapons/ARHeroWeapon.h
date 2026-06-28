// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/ARWeaponBase.h"
#include "ARTypes/ARStructTypes.h"
#include "GameplayAbilitySpecHandle.h"
#include "ARHeroWeapon.generated.h"


/**
 * 
 */
UCLASS()
class ASHESREBORN_API AARHeroWeapon : public AARWeaponBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponData")
	FARHeroWeaponData HeroWeaponData;

	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles);

	UFUNCTION(Blueprintpure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilitySpecHandles() const;
	
private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
};
