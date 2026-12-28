// Copyright Arhi Games. All Rights Reserved.


#include "Anim/AnimNotifyState_AttackIndicator.h"

#include "Decals/AttackIndicator.h"
#include "Helpers/AttackIndicatorStatics.h"

UAnimNotifyState_AttackIndicator::UAnimNotifyState_AttackIndicator()
{
#if WITH_EDITORONLY_DATA
	bShouldFireInEditor = false;
#endif
}

void UAnimNotifyState_AttackIndicator::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                                   const float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	AActor* Owner = MeshComp->GetOwner();
	
	FInstanceProgressInfo& InstanceProgressInfo = ProgressInfo.Add(MeshComp);
	InstanceProgressInfo.AttackIndicatorOwner = Owner;
	InstanceProgressInfo.AttackIndicator = SpawnAttackIndicator(MeshComp);
	InstanceProgressInfo.Duration = TotalDuration;
	InstanceProgressInfo.Elapsed = 0.f;
	InstanceProgressInfo.bMayMove = bMayMoveInitially;
	
	if (bRemoveWhenOwnerDestroyed && Owner)
	{
		Owner->OnDestroyed.AddDynamic(this, &UAnimNotifyState_AttackIndicator::OnOwnerDestroyed);
	}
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
			
			if (!bAttachToTarget && InstanceProgressInfo->bMayMove)
			{
				const float Progress = InstanceProgressInfo->Progress();
				const FTransform OverrideTransform = GetIndicatorTransformForProgress(MeshComp, Progress);
				if (!OverrideTransform.Equals(FTransform::Identity, UE_DOUBLE_KINDA_SMALL_NUMBER))
				{
					InstanceProgressInfo->AttackIndicator->UpdateAttackIndicatorTransform(OverrideTransform);
				}
			}
		}
	}
}

void UAnimNotifyState_AttackIndicator::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            const FAnimNotifyEventReference& EventReference)
{
	if (bRemoveOnEnd)
	{
		RemoveByMeshComponent(MeshComp);
	}
	
	if (bRemoveWhenOwnerDestroyed)
	{
		if (AActor* Owner = MeshComp->GetOwner())
		{
			Owner->OnDestroyed.RemoveAll(this);
		}
	}
	
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}

void UAnimNotifyState_AttackIndicator::OnOwnerDestroyed(AActor* Owner)
{
	RemoveByOwner(Owner);
}

void UAnimNotifyState_AttackIndicator::SetAttackIndicatorMovementState(USkeletalMeshComponent* MeshComp,
	const bool bNewMovementState)
{
	FInstanceProgressInfo* InstanceProgressInfo = ProgressInfo.Find(MeshComp);
	if (!InstanceProgressInfo)
	{
		return;
	}
	
	if (bAttachToTarget)
	{
		AActor* AttackIndicatorActor = CastChecked<AActor>(InstanceProgressInfo->AttackIndicator);
		
		if (bNewMovementState)
		{
			AttackIndicatorActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		}
		else
		{
			AActor* AttachmentTarget = GetAttachmentTargetActor(MeshComp);
			AttackIndicatorActor->AttachToActor(AttachmentTarget, FAttachmentTransformRules::KeepRelativeTransform);
		}
	}
	
	InstanceProgressInfo->bMayMove = bNewMovementState;
}

AActor* UAnimNotifyState_AttackIndicator::GetAttachmentTargetActor_Implementation(USkeletalMeshComponent* MeshComp) const
{
	return MeshComp->GetOwner();
}

FTransform UAnimNotifyState_AttackIndicator::GetIndicatorTransformForProgress_Implementation(
	USkeletalMeshComponent* MeshComp, const float Progress) const
{
	return MeshComp->GetOwner()->GetActorTransform();
}

void UAnimNotifyState_AttackIndicator::RemoveByMeshComponent(UMeshComponent* MeshComponent)
{
	if (FInstanceProgressInfo* InstanceProgressInfo = ProgressInfo.Find(MeshComponent); InstanceProgressInfo)
	{
		if (InstanceProgressInfo->AttackIndicator)
		{
			AActor* IndicatorActor = CastChecked<AActor>(InstanceProgressInfo->AttackIndicator);
			IndicatorActor->Destroy();
			InstanceProgressInfo->AttackIndicator = nullptr;
			
		}
		
		ProgressInfo.Remove(MeshComponent);
	}
}

void UAnimNotifyState_AttackIndicator::RemoveByOwner(AActor* Owner)
{
	UMeshComponent* MeshComponentToRemove = nullptr;
	
	for (TPair<TWeakObjectPtr<UMeshComponent>, FInstanceProgressInfo>& ProgressInfoPair : ProgressInfo)
	{
		FInstanceProgressInfo& InstanceProgressInfo = ProgressInfoPair.Value;
		if (InstanceProgressInfo.AttackIndicatorOwner == Owner && InstanceProgressInfo.AttackIndicator)
		{
			AActor* IndicatorActor = CastChecked<AActor>(InstanceProgressInfo.AttackIndicator);
			IndicatorActor->Destroy();
			InstanceProgressInfo.AttackIndicator = nullptr;
			
			MeshComponentToRemove = ProgressInfoPair.Key.Get();
			break;
		}
	}
	
	ProgressInfo.Remove(MeshComponentToRemove);
}

IAttackIndicator* UAnimNotifyState_AttackIndicator::SpawnAttackIndicator(USkeletalMeshComponent* SkeletalMeshComponent) const
{
	const FTransform AttackIndicatorTargetTransform = GetIndicatorTransformForProgress(SkeletalMeshComponent, 0.f);

	const UWorld* World = SkeletalMeshComponent->GetWorld();
	
	IAttackIndicator* AttackIndicator = nullptr;
	if (AttackIndicatorType == EAttackIndicatorType::Circle)
	{
		AttackIndicator = UAttackIndicatorStatics::CreateCircularAttackIndicator(World, AttackIndicatorMaterialInterface, 
			AttackIndicatorTargetTransform, Angle, InnerRadius).GetInterface();
	}
	else if (AttackIndicatorType == EAttackIndicatorType::CircleRing)
	{
		AttackIndicator = UAttackIndicatorStatics::CreateCircularAttackIndicatorRing(World,AttackIndicatorMaterialInterface, 
			AttackIndicatorTargetTransform, AttackIndicatorAmount, Angle, InnerRadius).GetInterface();	
	}
	else if (AttackIndicatorType == EAttackIndicatorType::Texture)
	{
		AttackIndicator = UAttackIndicatorStatics::CreateTextureBasedAttackIndicator(World, AttackIndicatorMaterialInterface,
			AttackIndicatorTargetTransform).GetInterface();
	}
	
	if (bAttachToTarget && bMayMoveInitially)
	{
		if (AActor* Actor = Cast<AActor>(AttackIndicator))
		{
			AActor* AttachmentTarget = GetAttachmentTargetActor(SkeletalMeshComponent);
			Actor->AttachToActor(AttachmentTarget, FAttachmentTransformRules::KeepRelativeTransform);
		}
	}
	
	return AttackIndicator;
}

void UAnimNotifyState_AttackIndicator::UpdateDynamicProgress(const FInstanceProgressInfo& InstanceProgressInfo) const
{
	const float Progress = InstanceProgressInfo.Progress();
	InstanceProgressInfo.AttackIndicator->SetIndicatorProgressDynamic(Progress);
}
