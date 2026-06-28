// From 1ABlades.


#include "AnimInstances/Hero/AshesHeroLinkedAnimLayer.h"
#include "AnimInstances/Hero/AshesHeroAnimInstance.h"

UAshesHeroAnimInstance* UAshesHeroLinkedAnimLayer::GetHeroAnimInstance() const
{
    return Cast<UAshesHeroAnimInstance>(GetOwningComponent()->GetAnimInstance());
} 
