// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AttackIndicatorStatics.generated.h"

class IAttackIndicator;

UCLASS()
class ENHANCEDATTACKINDICATOR_API UAttackIndicatorStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, meta = (WorldContext="WorldContextObject", AutoCreateRefTerm="InTransform"))
	static TScriptInterface<IAttackIndicator> CreateCircularAttackIndicator(const UObject* WorldContextObject, UMaterialInterface* InAttackIndicatorMaterial, 
		const FTransform& InTransform, const float Angle, const float InnerRadius = 0.f);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext="WorldContextObject", AutoCreateRefTerm="InTransform"))
	static TScriptInterface<IAttackIndicator> CreateCircularAttackIndicatorRing(const UObject* WorldContextObject, UMaterialInterface* InAttackIndicatorMaterial, 
		const FTransform& InTransform, const int32 InAttackIndicatorCount, const float Angle, const float InnerRadius = 0.f);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext="WorldContextObject", AutoCreateRefTerm="InTransform"))
	static TScriptInterface<IAttackIndicator> CreateTextureBasedAttackIndicator(const UObject* WorldContextObject, UMaterialInterface* InAttackIndicatorMaterial,
		const FTransform& InTransform);
};
