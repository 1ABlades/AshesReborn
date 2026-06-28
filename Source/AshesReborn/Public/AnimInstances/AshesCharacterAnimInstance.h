// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/AshesBaseAnimInstance.h"
#include "AshesCharacterAnimInstance.generated.h"

class AAshesRebornBaseCharacter;
class UCharacterMovementComponent;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UAshesCharacterAnimInstance : public UAshesBaseAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override; 	//在独立线程中安全更新动画蓝图变量，避免动画逻辑阻塞游戏主线程

protected:
	UPROPERTY()
	AAshesRebornBaseCharacter* OwningCharacter;

	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float GroundSpeed;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bHasAcceleration;
};
