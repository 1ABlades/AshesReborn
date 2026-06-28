// From 1ABlades.


#include "Characters/AshesRebornBaseCharacter.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "AbilitySystem/ARAttributeSet.h"

// Sets default values
AAshesRebornBaseCharacter::AAshesRebornBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;			//禁用Actor的Tick函数，使其不再每帧刷新
	PrimaryActorTick.bStartWithTickEnabled = false; //使Actor的Tick函数初始值为禁用，但是后续可进行修改

	GetMesh()->bReceivesDecals = false;				//使Actor的Mesh不能接收贴花

	ARAbilitySystemComponent = CreateDefaultSubobject<UARAbilitySystemComponent>(TEXT("ARAbilitySystemComponent"));

	ARAttributeSet = CreateDefaultSubobject<UARAttributeSet>(TEXT("ARAttributeSet"));
}

UAbilitySystemComponent* AAshesRebornBaseCharacter::GetAbilitySystemComponent() const 
{
	return GetARAbilitySystemComponent();
}

UPawnCombatComponent* AAshesRebornBaseCharacter::GetPawnCombatComponent() const
{
	return nullptr;
}

UPawnUIComponent* AAshesRebornBaseCharacter::GetPawnUIComponent() const
{
	return nullptr;
}

void AAshesRebornBaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (ARAbilitySystemComponent)
	{
		ARAbilitySystemComponent->InitAbilityActorInfo(this, this);	//初始化技能上下文ActorInfo
		
		ensureMsgf(!CharacterStartUpData.IsNull(), TEXT("Forget to assign start up data to %s"), *GetName());

	}

}



