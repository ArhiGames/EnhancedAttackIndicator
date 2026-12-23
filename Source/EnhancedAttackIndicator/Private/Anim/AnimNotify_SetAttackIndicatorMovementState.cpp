// Copyright Arhi Games. All Rights Reserved.


#include "Anim/AnimNotify_SetAttackIndicatorMovementState.h"

#include "Anim/AnimNotifyState_AttackIndicator.h"

void UAnimNotify_SetAttackIndicatorMovementState::Notify(USkeletalMeshComponent* MeshComp,
                                                           UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	for (const FAnimNotifyEvent& AnimNotifyEvent : Animation->Notifies)
	{
		if (UAnimNotifyState_AttackIndicator* AttackIndicatorState = Cast<UAnimNotifyState_AttackIndicator>(AnimNotifyEvent.NotifyStateClass))
		{
			AttackIndicatorState->SetAttackIndicatorMovementState(MeshComp, bNewMovementState);
		}	
	}
}
