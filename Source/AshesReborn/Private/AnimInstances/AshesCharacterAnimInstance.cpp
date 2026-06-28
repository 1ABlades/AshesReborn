// From 1ABlades.


#include "AnimInstances/AshesCharacterAnimInstance.h"
#include "Characters/AshesRebornBaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UAshesCharacterAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<AAshesRebornBaseCharacter>(TryGetPawnOwner());	//安全获取拥有当前动画实例的Pawn/Character对象
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();	//获取角色移动组件UCharacterMovementComponent
	}
}

void UAshesCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}
	GroundSpeed = OwningCharacter->GetVelocity().Size2D();	//获取水平移动速度

	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;	//获取加速度向量然后计算其平方和（最终目的为判断是否大于0，所以无需使用Size2D计算平方根），核心在于判断是否为玩家操作角色移动（加速度）
}
