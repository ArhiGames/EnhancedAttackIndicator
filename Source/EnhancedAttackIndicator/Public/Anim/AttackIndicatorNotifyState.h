// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AttackIndicatorNotifyState.generated.h"

UCLASS()
class ENHANCEDATTACKINDICATOR_API UAttackIndicatorNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Indicator Duration")
	bool bApplyScaleRateToProgress = true;
	
protected:
	struct FInstanceProgressInfo 
	{
		float Duration = 1.0f;
		float Elapsed = 0.f;
	};
	
	TMap<TWeakObjectPtr<UMeshComponent>, FInstanceProgressInfo> ProgressInfo{};
};
