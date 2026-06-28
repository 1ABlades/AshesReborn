// From 1ABlades.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ARWidgetBase.generated.h"

class UHeroUIComponent;
/**
 * 
 */
UCLASS()
class ASHESREBORN_API UARWidgetBase : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Owning Hero UI Compnent Initialized"))
	void BP_OnOwingHeroUIComponentInitialized(UHeroUIComponent* OwingHeroUIComponent);
};
