// Copyright Arhi Games. All Rights Reserved.


#include "Anim/AttackIndicatorNotifyState.h"

void UAttackIndicatorNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	FInstanceProgressInfo& InstanceProgressInfo = ProgressInfo.Add(MeshComp);
	InstanceProgressInfo.Duration = TotalDuration;
	InstanceProgressInfo.Elapsed = 0.f;
}

void UAttackIndicatorNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	if (FInstanceProgressInfo* InstanceProgressInfo = ProgressInfo.Find(MeshComp))
	{
		const float RateScale = bApplyScaleRateToProgress ? FMath::Abs(Animation->RateScale) : 1.f;
		InstanceProgressInfo->Elapsed += FrameDeltaTime * RateScale;
	}
}

void UAttackIndicatorNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	ProgressInfo.Remove(MeshComp);
}
