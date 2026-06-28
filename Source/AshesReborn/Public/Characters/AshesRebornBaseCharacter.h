// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interfaces/PawnCombatInterface.h"
#include "Interfaces/PawnUIInterface.h"
#include "AshesRebornBaseCharacter.generated.h"

class UARAbilitySystemComponent;
class UARAttributeSet;
class UDataAsset_StartUpDataBase;

UCLASS()
class ASHESREBORN_API AAshesRebornBaseCharacter : public ACharacter, public IAbilitySystemInterface, public IPawnCombatInterface, public IPawnUIInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAshesRebornBaseCharacter();

	//~ Begin IAbilitySystemInterface Interface.
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface Interface

	//~ Begin IPawnCombatInterface Interface.
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End IPawnCombatInterface Interface
	// 
	//~ Begin IPawnUIInterface Interface.
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	//~ End IPawnUIInterface Interface

protected:
	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UARAbilitySystemComponent* ARAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UARAttributeSet* ARAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<UDataAsset_StartUpDataBase> CharacterStartUpData;	//资源引用但不立刻加载（软指针对象）

public:
	//对外提供当前类中这两个变量的只读访问，且通过内联方式提升访问效率
	FORCEINLINE UARAbilitySystemComponent* GetARAbilitySystemComponent() const { return ARAbilitySystemComponent; }

	FORCEINLINE UARAttributeSet* GetARAttributeSet() const { return ARAttributeSet; }

};
