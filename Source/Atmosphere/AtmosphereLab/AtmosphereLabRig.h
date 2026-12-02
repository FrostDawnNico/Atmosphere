#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AtmosphereLabRig.generated.h"

class UDirectionalLightComponent;
class UPostProcessComponent;
class USkyAtmosphereComponent;
class USkyLightComponent;
class UExponentialHeightFogComponent;

UCLASS()
class ATMOSPHERE_API AAtmosphereLabRig : public AActor
{
	GENERATED_BODY()

public:
	AAtmosphereLabRig();
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Atmosphere Lab")
	TObjectPtr<UDirectionalLightComponent> Sun;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Atmosphere Lab")
	TObjectPtr<USkyAtmosphereComponent> SkyAtmosphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Atmosphere Lab")
	TObjectPtr<USkyLightComponent> SkyLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Atmosphere Lab")
	TObjectPtr<UPostProcessComponent> Exposure;
	// L2 new
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Atmosphere Lab")
	TObjectPtr<UExponentialHeightFogComponent> Fog;
	
	
	// 限制 Details 面板输入
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Atmosphere Lab", meta=(ClampMin="-90.0", ClampMax="90.0", Units="deg"))
	float SunElevation = 25.0f; // 高度角

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Atmosphere Lab", meta=(Units="deg"))
	float SunAzimuth = 30.0f; // 方位角

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Atmosphere Lab", meta=(ClampMin="0.0", Units="lx"))
	float SunLux = 100000.0f; // 光照度

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Atmosphere Lab", meta=(ClampMin="-10.0", ClampMax="20.0"))
	float FixedEV100 = 15.0f; // 曝光值

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Atmosphere Lab|Fog", meta=(ClampMin="0.0"))
	float FogDensity = 0.0f; // 高度雾密度
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category="Atmosphere Lab")
	void ApplySettings();
};
