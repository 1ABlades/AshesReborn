// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PawnExtensionComponentBase.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ASHESREBORN_API UPawnExtensionComponentBase : public UActorComponent
{
	GENERATED_BODY()

protected:
	//安全获取当前对象所属的pawn
	template <class T>
	T* GetOwningPawn() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, APawn>::Value, "'T' Template Parameter to GetPawn must be derived from APawn");	//强制要求模板类型必须时APawn的子类
		return CastChecked<T>(GetOwner());	//获取所有者，发生错误触发断点
	}

	APawn* GetOwningPawn() const
	{
		return GetOwningPawn<APawn>();
	}
	
	template <class T>
	T* GetOwningController() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, AController>::Value, "'T' Template Parameter to GetController must be derived from AController");
		return GetOwningPawn<APawn>()->GetController<T>();	//泛型函数，获取后无需转换类型
	}
};
