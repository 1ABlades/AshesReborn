// From 1ABlades.


#include "AbilitySystem/ARAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "ARFunctionLibrary.h"
#include "AshesRebornGameplayTag.h"
#include "Interfaces/PawnUIInterface.h"
#include "Components/UI/PawnUIComponent.h"
#include "Components/UI/HeroUIComponent.h"

#include "AshesRebornDebugHelper.h"

UARAttributeSet::UARAttributeSet()
{
	InitCurrentHealth(1.f);
	InitMaxHealth(1.f);
	InitMaxRage(1.f);
	InitCurrentRage(1.f);
	InitAttackPower(1.f);
	InitDefensePower(1.f);
}

void UARAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)		//受击回调函数
{
	//获取UI组件以广播
	if (!CachedPawnUIInterface.IsValid())
	{
		CachedPawnUIInterface = TWeakInterfacePtr<IPawnUIInterface>(Data.Target.GetAvatarActor());
	}

	checkf(CachedPawnUIInterface.IsValid(), TEXT("%s didn't implement IPawnUIInterface"), *Data.Target.GetAvatarActor()->GetActorNameOrLabel());

	UPawnUIComponent* PawnUIComponent = CachedPawnUIInterface->GetPawnUIComponent();

	checkf(PawnUIComponent, TEXT("Couldn't extrac a PawnUIComponent from %s"), *Data.Target.GetAvatarActor()->GetActorNameOrLabel());


	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())	//判断当前正在触发的属性
	{
		const float NewCurrentHealth = FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth());	//限制生命数值范围

		SetCurrentHealth(NewCurrentHealth);

		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth() / GetMaxHealth());		//广播生命值
	}

	if (Data.EvaluatedData.Attribute == GetCurrentRageAttribute())
	{
		const float NewCurrentRage = FMath::Clamp(GetCurrentRage(), 0.f, GetMaxRage());

		SetCurrentRage(NewCurrentRage);

		if (UHeroUIComponent* HeroUIComponent = CachedPawnUIInterface->GetHeroUIComponent())
		{
			HeroUIComponent->OnCurrentRageChanged.Broadcast(GetCurrentRage() / GetMaxRage());
		}
	}

	if (Data.EvaluatedData.Attribute == GetDamageTakenAttribute())
	{
		const float OldHealth = GetCurrentHealth();
		const float DamageDone = GetDamageTaken();

		const float NewCurrentHealth = FMath::Clamp(OldHealth - DamageDone, 0.f, GetMaxHealth());

		SetCurrentHealth(NewCurrentHealth);

		const FString DebugString = FString::Printf(
			TEXT("Old Health: %f, Damage Done: %f, NewCurrentHealth: %f"),
			OldHealth,
			DamageDone,
			NewCurrentHealth
		);
		Debug::Print(DebugString, FColor::Green);

		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth() / GetMaxHealth());		//广播生命值

		if (GetCurrentHealth() == 0.f)
		{
			UARFunctionLibrary::AddGameplayTagToActorIfNone(Data.Target.GetAvatarActor(), AshesRebornGameplayTags::Shared_Status_Dead);
		}
	}
}
