// Copyright Arhi Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttackIndicator.h"
#include "GameFramework/Actor.h"
#include "AttackIndicatorDecalCollection.generated.h"

UCLASS(HideCategories=(Collision, Attachment, Actor, Input, Replication), ShowCategories=("Input|MouseInput", "Input|TouchInput"))
class ENHANCEDATTACKINDICATOR_API AAttackIndicatorDecalCollection : public AActor, public IAttackIndicator
{
	GENERATED_BODY()

public:
	AAttackIndicatorDecalCollection();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<USceneComponent> SceneComponent;
	
public:
	UFUNCTION(BlueprintCallable)
	virtual UDecalComponent* AddAttackIndicator(UMaterialInterface* MaterialInterface, const FTransform& InTransformOffset, bool bRequireDynamicMaterial = true);
	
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
