// Copyright Arhi Games. All Rights Reserved.


#include "Helpers/AttackIndicatorStatics.h"

#include "Decals/AttackIndicatorDecal.h"
#include "Decals/AttackIndicatorDecalCollection.h"

TScriptInterface<IAttackIndicator> UAttackIndicatorStatics::CreateCircularAttackIndicator(
	const UObject* WorldContextObject, UMaterialInterface* InAttackIndicatorMaterial, 
	const FTransform& InTransform, const float Angle, const float InnerRadius)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return nullptr;
	}
	
	if (AAttackIndicatorDecal* AttackIndicatorDecal = World->SpawnActor<AAttackIndicatorDecal>(AAttackIndicatorDecal::StaticClass(), InTransform))
	{
		AttackIndicatorDecal->SetIndicatorDecalMaterial(InAttackIndicatorMaterial, true);
		AttackIndicatorDecal->SetCircularAttackIndicatorDataDynamic(Angle, InnerRadius);
		return AttackIndicatorDecal;
	}
	
	return nullptr;
}

TScriptInterface<IAttackIndicator> UAttackIndicatorStatics::CreateCircularAttackIndicatorRing(const UObject* WorldContextObject,
	UMaterialInterface* InAttackIndicatorMaterial, const FTransform& InTransform, const int32 InAttackIndicatorCount,
	const float Angle, const float InnerRadius)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return nullptr;
	}
	
	AAttackIndicatorDecalCollection* DecalCollection = World->SpawnActor<AAttackIndicatorDecalCollection>(
		AAttackIndicatorDecalCollection::StaticClass(), InTransform);
	if (!DecalCollection)
	{
		return nullptr;
	}
	
	const float YawStep = 360.f / InAttackIndicatorCount;
	for (int32 i = 0; i < InAttackIndicatorCount; i++)
	{
		const float Yaw = YawStep * i;
		const FRotator RotatorOffset{ 0.f, 0.f, Yaw };
		FTransform Transform{ RotatorOffset, FVector::ZeroVector };
		
		DecalCollection->AddAttackIndicator(InAttackIndicatorMaterial, Transform, true);
	}
	
	DecalCollection->SetCircularAttackIndicatorDataDynamic(Angle, InnerRadius);
	
	return DecalCollection;
}

TScriptInterface<IAttackIndicator> UAttackIndicatorStatics::CreateTextureBasedAttackIndicator(
	const UObject* WorldContextObject, UMaterialInterface* InAttackIndicatorMaterial, const FTransform& InTransform)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return nullptr;
	}
	
	if (AAttackIndicatorDecal* AttackIndicatorDecal = World->SpawnActor<AAttackIndicatorDecal>(AAttackIndicatorDecal::StaticClass(), InTransform))
	{
		AttackIndicatorDecal->SetIndicatorDecalMaterial(InAttackIndicatorMaterial, true);
		AttackIndicatorDecal->SetIndicatorProgressDynamic(0.f);
		return AttackIndicatorDecal;
	}
	
	return nullptr;
}
