// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "Types/AttackIndicatorTypes.h"
#include "AnimNotifyState_AttackIndicator.generated.h"

class IAttackIndicator;
enum class EAttackIndicatorType : uint8;

UCLASS(const, Hidecategories = Object, CollapseCategories, meta = (DisplayName = "Show Attack Indicator"))
class ENHANCEDATTACKINDICATOR_API UAnimNotifyState_AttackIndicator : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	UAnimNotifyState_AttackIndicator();
	
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator")
	EAttackIndicatorType AttackIndicatorType = EAttackIndicatorType::Circle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator")
	TObjectPtr<UMaterialInterface> AttackIndicatorMaterialInterface;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator")
	bool bRemoveWhenOwnerDestroyed = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Circle",
		meta = (EditCondition = "AttackIndicatorType == EAttackIndicatorType::Circle || AttackIndicatorType == EAttackIndicatorType::CircleRing", EditConditionHides))
	float Angle = 15.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Circle",
		meta = (EditCondition = "AttackIndicatorType == EAttackIndicatorType::Circle || AttackIndicatorType == EAttackIndicatorType::CircleRing", EditConditionHides))
	float Radius = 0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Circle",
		meta = (EditCondition = "AttackIndicatorType == EAttackIndicatorType::Circle || AttackIndicatorType == EAttackIndicatorType::CircleRing", EditConditionHides))
	float InnerRadius = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Circle",
		meta = (EditCondition = "AttackIndicatorType == EAttackIndicatorType::CircleRing", EditConditionHides))
	int32 AttackIndicatorAmount = 4;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Progress")
	bool bDynamicProgress = true;
	/** If this is not set to true, you have to manage it yourself. This can easily lead to a tone of decal actors being present in the level but not used */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Progress")
	bool bRemoveOnEnd = true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Progress")
	bool bApplyScaleRateToProgress = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Attachment")
	bool bMayMoveInitially = true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Indicator|Attachment", meta = (EditCondition = "bMayMoveInitially == true"))
	bool bAttachToTarget = false;
	
public:
	void SetAttackIndicatorMovementState(USkeletalMeshComponent* MeshComp, const bool bNewMovementState);
	
protected:
	UFUNCTION(BlueprintNativeEvent)
	AActor* GetAttachmentTargetActor(USkeletalMeshComponent* MeshComp) const;
	UFUNCTION(BlueprintNativeEvent)
	FTransform GetIndicatorTransformForProgress(USkeletalMeshComponent* MeshComp, const float Progress) const;
	
protected:
	virtual AActor* GetAttachmentTargetActor_Implementation(USkeletalMeshComponent* MeshComp) const;
	virtual FTransform GetIndicatorTransformForProgress_Implementation(USkeletalMeshComponent* MeshComp, const float Progress) const;
	
protected:
	void RemoveByMeshComponent(UMeshComponent* MeshComponent);
	void RemoveByOwner(AActor* Owner);
	
protected:
	struct FInstanceProgressInfo 
	{
		TWeakObjectPtr<AActor> AttackIndicatorOwner;
		IAttackIndicator* AttackIndicator;
		float Duration = 1.0f;
		float Elapsed = 0.f;
		bool bMayMove = true;
		
		float Progress() const
		{
			return Elapsed / Duration;
		}
	};
	
	TMap<TWeakObjectPtr<UMeshComponent>, FInstanceProgressInfo> ProgressInfo{};
	
protected:
	IAttackIndicator* SpawnAttackIndicator(USkeletalMeshComponent* SkeletalMeshComponent) const;
	
private:
	UFUNCTION()
	void OnOwnerDestroyed(AActor* Owner);
	
private:
	void UpdateDynamicProgress(const FInstanceProgressInfo& InstanceProgressInfo) const;
};
