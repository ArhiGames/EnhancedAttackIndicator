// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttackIndicatorTypes.generated.h"

UENUM(BlueprintType)
enum class EAttackIndicatorType : uint8
{
	Circle = 0,
	CircleRing,
	Texture
};
