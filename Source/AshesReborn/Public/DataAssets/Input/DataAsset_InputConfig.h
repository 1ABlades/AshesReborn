// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "DataAsset_InputConfig.generated.h"

class UInputAction;
class UInputMappingContext;
/**
 * 
 */
USTRUCT(BlueprintType)		//使结构体蓝图可见
struct FAshesRebornInputActionConfig
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))    //添加元数据，仅显示InputTag类型的GameplayTag
	FGameplayTag InputTag;		//输入内容

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* InputAction;		//Enhanced系统中定义输入产生的动作

	bool IsValid() const
	{
		return InputTag.IsValid() && InputAction;
	}
};


UCLASS()
class ASHESREBORN_API UDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputMappingContext* DefaultMappingContext;	//管理和映射玩家的输入操作

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FAshesRebornInputActionConfig> NativeInputActions;

	//通过用户输入对比映射库，返回输入动作
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FAshesRebornInputActionConfig> AbilityInputActions;
};
