// Copyright Arhi Games. All Rights Reserved.


#include "Anim/AnimNotifyState_AttackIndicator.h"

#include "Decals/AttackIndicator.h"
#include "Helpers/AttackIndicatorStatics.h"

UAnimNotifyState_AttackIndicator::UAnimNotifyState_AttackIndicator()
{
	bShouldFireInEditor = false;
}

void UAnimNotifyState_AttackIndicator::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                                   const float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	FInstanceProgressInfo& InstanceProgressInfo = ProgressInfo.Add(MeshComp);
	InstanceProgressInfo.Duration = TotalDuration;
	InstanceProgressInfo.Elapsed = 0.f;
	InstanceProgressInfo.AttackIndicator = SpawnAttackIndicator(MeshComp);
}

void UAnimNotifyState_AttackIndicator::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	if (FInstanceProgressInfo* InstanceProgressInfo = ProgressInfo.Find(MeshComp))
	{
		const float RateScale = bApplyScaleRateToProgress ? FMath::Abs(Animation->RateScale) : 1.f;
		InstanceProgressInfo->Elapsed += FrameDeltaTime * RateScale;
		
		if (InstanceProgressInfo->AttackIndicator)
		{
			if (bDynamicProgress)
			{
				UpdateDynamicProgress(*InstanceProgressInfo);
			}
			
			if (bAttachToTarget)
			{
				const FTransform AttackIndicatorTargetTransform = GetAttackIndicatorTargetTransform(MeshComp);
				InstanceProgressInfo->AttackIndicator->UpdateAttackIndicatorTransform(AttackIndicatorTargetTransform);
			}
		}
	}
}

void UAnimNotifyState_AttackIndicator::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (bRemoveOnEnd)
	{
		if (FInstanceProgressInfo* InstanceProgressInfo = ProgressInfo.Find(MeshComp); InstanceProgressInfo->AttackIndicator)
		{
			InstanceProgressInfo->AttackIndicator->RemoveAttackIndicator();
			InstanceProgressInfo->AttackIndicator = nullptr;
		}
	}
	
	ProgressInfo.Remove(MeshComp);
}

AActor* UAnimNotifyState_AttackIndicator::GetAttachmentTargetActor_Implementation(USkeletalMeshComponent* MeshComp) const
{
	return MeshComp->GetOwner();
}

FTransform UAnimNotifyState_AttackIndicator::GetSpawnTransform_Implementation(USkeletalMeshComponent* MeshComp) const
{
	return MeshComp->GetOwner()->GetActorTransform();
}

FTransform UAnimNotifyState_AttackIndicator::GetAttackIndicatorTargetTransform(USkeletalMeshComponent* MeshComp) const
{
	if (bAttachToTarget)
	{
		if (const AActor* TargetActor = GetAttachmentTargetActor(MeshComp))
		{
			return TargetActor->GetActorTransform();
		}
	}
	else
	{
		return GetSpawnTransform(MeshComp);
	}
	
	return FTransform::Identity;
}

IAttackIndicator* UAnimNotifyState_AttackIndicator::SpawnAttackIndicator(USkeletalMeshComponent* SkeletalMeshComponent)
{
	const FTransform AttackIndicatorTargetTransform = GetAttackIndicatorTargetTransform(SkeletalMeshComponent);
	
	UWorld* World = SkeletalMeshComponent->GetWorld();
	if (AttackIndicatorType == EAttackIndicatorType::Circle)
	{
		return UAttackIndicatorStatics::CreateCircularAttackIndicator(World, AttackIndicatorMaterialInterface, 
			AttackIndicatorTargetTransform, Angle, InnerRadius).GetInterface();
	}
	
	if (AttackIndicatorType == EAttackIndicatorType::CircleRing)
	{
		return UAttackIndicatorStatics::CreateCircularAttackIndicatorRing(World,AttackIndicatorMaterialInterface, 
			AttackIndicatorTargetTransform, AttackIndicatorAmount, Angle, InnerRadius).GetInterface();	
	}
	
	if (AttackIndicatorType == EAttackIndicatorType::Texture)
	{
		return UAttackIndicatorStatics::CreateTextureBasedAttackIndicator(World, AttackIndicatorMaterialInterface,
			AttackIndicatorTargetTransform).GetInterface();
	}
	
	return nullptr;
}

void UAnimNotifyState_AttackIndicator::UpdateDynamicProgress(const FInstanceProgressInfo& InstanceProgressInfo)
{
	const float Progress = InstanceProgressInfo.Elapsed / InstanceProgressInfo.Duration;
	InstanceProgressInfo.AttackIndicator->SetIndicatorProgressDynamic(Progress);
}
