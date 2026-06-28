// From 1ABlades.


#include "ARFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/ARAbilitySystemComponent.h"
#include "Interfaces/PawnCombatInterface.h"

UARAbilitySystemComponent* UARFunctionLibrary::NativeGetARASCFromActor(AActor* InActor)
{
    check(InActor);

    return CastChecked<UARAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InActor));
}

void UARFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
    UARAbilitySystemComponent* ASC = NativeGetARASCFromActor(InActor);

    if (!ASC->HasMatchingGameplayTag(TagToAdd))
    {
        ASC->AddLooseGameplayTag(TagToAdd);
    }
}

void UARFunctionLibrary::RemoveGameplayTagFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
    UARAbilitySystemComponent* ASC = NativeGetARASCFromActor(InActor);

    if (ASC->HasMatchingGameplayTag(TagToRemove))
    {
        ASC->RemoveLooseGameplayTag(TagToRemove);
    }
}

bool UARFunctionLibrary::NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck)
{
    UARAbilitySystemComponent* ASC = NativeGetARASCFromActor(InActor);

    return ASC->HasMatchingGameplayTag(TagToCheck);
}

void UARFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, EARConfirmType& OutConfirmType)
{
    OutConfirmType = NativeDoesActorHaveTag(InActor, TagToCheck) ? EARConfirmType::Yes : EARConfirmType::No;
}

UPawnCombatComponent* UARFunctionLibrary::NativeGetPawnCombatComponentFromActor(AActor* InActor)
{
    check(InActor);

    if (IPawnCombatInterface* PawnCombatInterface = Cast<IPawnCombatInterface>(InActor))
    {
        return PawnCombatInterface->GetPawnCombatComponent();
    }

    return nullptr;
}

UPawnCombatComponent* UARFunctionLibrary::BP_GetPawnCombatComponentFromActor(AActor* InActor, EARValidType& OutValidType)
{
    UPawnCombatComponent* CombatComponent = NativeGetPawnCombatComponentFromActor(InActor);

    OutValidType = CombatComponent ? EARValidType::Valid : EARValidType::Invalid;

    return CombatComponent;
}
