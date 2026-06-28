// From 1ABlades.


#include "Widgets/ARWidgetBase.h"
#include "Interfaces/PawnUIInterface.h"

void UARWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(GetOwningPlayerPawn()))
	{
		if (UHeroUIComponent* HeroUIComponent = PawnUIInterface->GetHeroUIComponent())
		{
			BP_OnOwingHeroUIComponentInitialized(HeroUIComponent);
		}
	}
}
