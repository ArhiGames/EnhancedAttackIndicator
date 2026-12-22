// Copyright Arhi Games. All Rights Reserved.


#include "Decals/AttackIndicatorDecalCollection.h"

#include "Components/DecalComponent.h"

AAttackIndicatorDecalCollection::AAttackIndicatorDecalCollection()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
	SetRootComponent(SceneComponent);
}

UDecalComponent* AAttackIndicatorDecalCollection::AddAttackIndicator(UMaterialInterface* MaterialInterface,
	const FTransform& InTransformOffset, const bool bRequireDynamicMaterial)
{
	if (UDecalComponent* DecalComponent = NewObject<UDecalComponent>(this, UDecalComponent::StaticClass()))
	{
		DecalComponent->RegisterComponent();
		
		DecalComponent->SetDecalMaterial(MaterialInterface);
		if (bRequireDynamicMaterial)
		{
			DecalComponent->CreateDynamicMaterialInstance();
		}
		
		DecalComponent->AttachToComponent(SceneComponent, FAttachmentTransformRules::KeepRelativeTransform);
		
		const FRotator DownFacingOffsetRotator = FRotator{ -90.f, 0.f, 0.f };
		const FTransform ConstantOffsetTransform = FTransform{ DownFacingOffsetRotator , FVector::ZeroVector };
		DecalComponent->SetRelativeTransform(InTransformOffset * ConstantOffsetTransform);
		
		return DecalComponent;
	}
	
	return nullptr;
}

void AAttackIndicatorDecalCollection::SetIndicatorDecalMaterial(UMaterialInterface* MaterialInterface,
    const bool bRequireDynamicMaterial)
{
	TArray<UDecalComponent*> DecalComponents{};
	GetComponents<UDecalComponent*>(DecalComponents);
	
	for (UDecalComponent* DecalComponent : DecalComponents)
	{
		DecalComponent->SetDecalMaterial(MaterialInterface);
		if (bRequireDynamicMaterial)
		{
			DecalComponent->CreateDynamicMaterialInstance();
		}
	}
}

void AAttackIndicatorDecalCollection::SetIndicatorProgressDynamic(const float Progress) const
{
	TArray<UDecalComponent*> DecalComponents{};
	GetComponents<UDecalComponent*>(DecalComponents);
	
	for (const UDecalComponent* DecalComponent : DecalComponents)
	{
		if (UMaterialInstanceDynamic* MaterialInstanceDynamic = CastChecked<UMaterialInstanceDynamic>(DecalComponent->GetDecalMaterial()))
		{
			MaterialInstanceDynamic->SetScalarParameterValue(FName{ "Progress" }, Progress);
		} 
	}
}

void AAttackIndicatorDecalCollection::SetCircularAttackIndicatorDataDynamic(const float Angle,
	const float InnerRadius) const
{
	TArray<UDecalComponent*> DecalComponents{};
	GetComponents<UDecalComponent*>(DecalComponents);
	
	for (const UDecalComponent* DecalComponent : DecalComponents)
	{
		if (UMaterialInstanceDynamic* MaterialInstanceDynamic = CastChecked<UMaterialInstanceDynamic>(DecalComponent->GetDecalMaterial()))
		{
			MaterialInstanceDynamic->SetScalarParameterValue(FName{ "Angle" }, Angle);
			MaterialInstanceDynamic->SetScalarParameterValue(FName{ "InnerRadius" }, InnerRadius);
		} 
	}
}

void AAttackIndicatorDecalCollection::UpdateAttackIndicatorTransform(const FTransform& NewTransform)
{
	SetActorTransform(NewTransform);
}

void AAttackIndicatorDecalCollection::RemoveAttackIndicator()
{
	Destroy();
}
