// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnExtensionComponentBase.h"
#include "GameplayTagContainer.h"
#include "Items/Weapons/ARWeaponBase.h"
#include "PawnCombatComponent.generated.h"

UENUM(BlueprintType)
enum class EToggleDamageType : uint8
{
	CurrentEquipedWeapon,
	LeftHand,
	RightHand
};
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UPawnCombatComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "AR|Combat")
	void RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AARWeaponBase* InWeaponToRegister, bool bResgiterAsEquippedWeapon = false);

	UFUNCTION(BlueprintCallable, Category = "AR|Combat")
	AARWeaponBase* GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const;

	UPROPERTY(BluePrintReadWrite, Category = "AR|ComBat")
	FGameplayTag CurrentEquippedWeaponTag;

	UFUNCTION(BlueprintCallable, Category = "AR|Combat")
	AARWeaponBase* GetCharacterCurrentEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category = "AR|Combat")
	void ToggleWeaponCollsion(bool bShouldEnable, EToggleDamageType ToggleDamageType = EToggleDamageType::CurrentEquipedWeapon);

	virtual void OnHitTargetActor(AActor* HitActor);
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActer);

protected:
	TArray<AActor*> OverlappedActors;

private:
	TMap<FGameplayTag, AARWeaponBase*> CharacterCarriedWeaponMap;	//键值对容器，储存人物携带的武器
};
