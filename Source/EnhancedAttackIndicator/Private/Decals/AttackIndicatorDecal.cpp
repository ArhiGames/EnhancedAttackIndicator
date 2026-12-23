// Copyright Arhi Games. All Rights Reserved.


#include "Decals/AttackIndicatorDecal.h"

#include "Components/DecalComponent.h"


AAttackIndicatorDecal::AAttackIndicatorDecal()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetDecal()->DecalSize = FVector{ 2048.f, 256.f, 256.f };
}

void AAttackIndicatorDecal::SetIndicatorDecalMaterial(UMaterialInterface* MaterialInterface, const bool bRequireDynamicMaterial)
{
	SetDecalMaterial(MaterialInterface);
	if (bRequireDynamicMaterial)
	{
		GetDecal()->CreateDynamicMaterialInstance();
	}
	
	SetIndicatorProgressDynamic(0.f);
}

void AAttackIndicatorDecal::SetIndicatorProgressDynamic(const float Progress) const
{
	if (UMaterialInstanceDynamic* MaterialInstanceDynamic = CastChecked<UMaterialInstanceDynamic>(GetDecalMaterial()))
	{
		MaterialInstanceDynamic->SetScalarParameterValue(FName{ "Progress" }, Progress);
	}
}

void AAttackIndicatorDecal::SetCircularAttackIndicatorDataDynamic(const float Angle, const float InnerRadius) const
{
	if (UMaterialInstanceDynamic* MaterialInstanceDynamic = CastChecked<UMaterialInstanceDynamic>(GetDecalMaterial()))
	{
		MaterialInstanceDynamic->SetScalarParameterValue(FName{ "Angle" }, Angle);
		MaterialInstanceDynamic->SetScalarParameterValue(FName{ "InnerRadius" }, InnerRadius);
	}
}

void AAttackIndicatorDecal::UpdateAttackIndicatorTransform(const FTransform& NewTransform)
{
	FTransform Transform = NewTransform;
	Transform.SetRotation(FQuat::MakeFromRotator(FRotator{ -90.f, Transform.GetRotation().X, Transform.GetRotation().Z }));
	SetActorTransform(Transform);
}