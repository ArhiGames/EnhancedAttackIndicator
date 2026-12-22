// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "AttackIndicator.generated.h"

UINTERFACE()
class UAttackIndicator : public UInterface
{
	GENERATED_BODY()
};

class ENHANCEDATTACKINDICATOR_API IAttackIndicator
{
	GENERATED_BODY()

public:
	/** 
	 * Overwrites the indicator decal material
	 * @param MaterialInterface the new decal material
	 * @param bRequireDynamicMaterial whether a MaterialInstanceDynamic is created, this should be true if you use ...Dynamic functions. Turn off if not needed as turning it off saves performance
	 */
	virtual void SetIndicatorDecalMaterial(UMaterialInterface* MaterialInterface, bool bRequireDynamicMaterial = true) = 0;
	
	/** 
	 * Dynamically sets the progress to Progress. Dynamic material required
	 * @param Progress new progress from 0.0 - 1.0
	 */
	virtual void SetIndicatorProgressDynamic(const float Progress) const = 0;
	
	/** 
	 * Sets data used for circular attack indicators, like Angle and Inner Radius. Dynamic material required.
	 * @param Angle the new angle of the circle part of the indicator
	 * @param InnerRadius inner part of this radius is not rendered; 0.0 - 0.5 as Radius normally is 0.5
	 */
	virtual void SetCircularAttackIndicatorDataDynamic(const float Angle, const float InnerRadius = 0.f) const = 0;
	
	virtual void UpdateAttackIndicatorTransform(const FTransform& NewTransform) = 0;
	
	/**
	 * Removes the attack indicator from the level
	 */
	virtual void RemoveAttackIndicator() = 0;
};
