// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/AshesCharacterAnimInstance.h"
#include "AshesHeroAnimInstance.generated.h"

class AHeroCharacter;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UAshesHeroAnimInstance : public UAshesCharacterAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|Refrence")
	AHeroCharacter* OwningHeroCharacter;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bShouldEnterRelaxState; 

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float EnterRelaxStateThreshold = 5.f;

	float IdleElpasedTime;
};
