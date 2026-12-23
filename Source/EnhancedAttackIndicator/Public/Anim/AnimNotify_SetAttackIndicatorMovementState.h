// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_SetAttackIndicatorMovementState.generated.h"

UCLASS()
class ENHANCEDATTACKINDICATOR_API UAnimNotify_SetAttackIndicatorMovementState : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator")
	bool bNewMovementState = false;
	
public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override; 
};
