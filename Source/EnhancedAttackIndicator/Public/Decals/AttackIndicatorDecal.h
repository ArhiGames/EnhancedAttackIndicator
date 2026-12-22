// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttackIndicator.h"
#include "Engine/DecalActor.h"
#include "AttackIndicatorDecal.generated.h"

UCLASS()
class ENHANCEDATTACKINDICATOR_API AAttackIndicatorDecal : public ADecalActor, public IAttackIndicator
{
	GENERATED_BODY()

public:
	AAttackIndicatorDecal();
	
public:
	UFUNCTION(BlueprintCallable)
	virtual void SetIndicatorDecalMaterial(UMaterialInterface* MaterialInterface, bool bRequireDynamicMaterial = true) override;
	
	UFUNCTION(BlueprintCallable)
	virtual void SetIndicatorProgressDynamic(const float Progress) const override;
	UFUNCTION(BlueprintCallable)
	virtual void SetCircularAttackIndicatorDataDynamic(const float Angle, const float InnerRadius = 0.f) const override;
	
	UFUNCTION(BlueprintCallable)
	virtual void UpdateAttackIndicatorTransform(const FTransform& NewTransform) override;
	UFUNCTION(BlueprintCallable)
	virtual void RemoveAttackIndicator() override;
};
