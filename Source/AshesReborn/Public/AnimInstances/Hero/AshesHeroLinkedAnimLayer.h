// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/AshesBaseAnimInstance.h"
#include "AshesHeroLinkedAnimLayer.generated.h"

class UAshesHeroAnimInstance;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UAshesHeroLinkedAnimLayer : public UAshesBaseAnimInstance
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, meta = (BlueprintThreadSafe))
	UAshesHeroAnimInstance* GetHeroAnimInstance() const;
};
