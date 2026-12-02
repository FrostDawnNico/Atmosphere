#include "AtmosphereLabRig.h"

#include "Components/SceneComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"

#include "Components/ExponentialHeightFogComponent.h"

AAtmosphereLabRig::AAtmosphereLabRig()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	RootComponent->SetMobility(EComponentMobility::Movable);

	// 创建
	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	SkyAtmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	Exposure = CreateDefaultSubobject<UPostProcessComponent>(TEXT("Exposure"));

	// L2 new
	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	
	// 挂接
	Sun->SetupAttachment(RootComponent);
	SkyAtmosphere->SetupAttachment(RootComponent);
	SkyLight->SetupAttachment(RootComponent);
	Exposure->SetupAttachment(RootComponent);

	// L2 new
	Fog->SetupAttachment(RootComponent);
	
	Sun->SetMobility(EComponentMobility::Movable); // 显式默认值
	Sun->SetAtmosphereSunLight(true); // 显式默认值
	SkyLight->SetMobility(EComponentMobility::Movable); // 默认 Stationary
	SkyLight->SetRealTimeCaptureEnabled(true); // 默认 false

	Exposure->bUnbound = true; // 显式默认值
	Exposure->Priority = 100.0f; // 默认 0.0f，提高后处理优先级

	// L2 new
	Fog->SetFogDensity(0.0f);
	Fog->SetSecondFogDensity(0.0f);
	Fog->SetVolumetricFog(false);
	
	// 覆盖默认后处理的曝光设置
	auto& Settings = Exposure->Settings;
	Settings.bOverride_AutoExposureMinBrightness = true; // 最小曝光覆盖开关
	Settings.bOverride_AutoExposureMaxBrightness = true; // 最大曝光覆盖开关
	Settings.bOverride_AutoExposureBias = true; // 曝光补偿
	Settings.AutoExposureBias = 0.0f;
	Settings.bOverride_LocalExposureMethod = true; // 局部曝光算法
	Settings.LocalExposureMethod = ELocalExposureMethod::Bilateral; // 显式默认，双边滤波，画面亮度分成整体亮暗和细节两层
	Settings.bOverride_LocalExposureHighlightContrastScale = true; // 高光对比度
	Settings.LocalExposureHighlightContrastScale = 1.0f; // 项目默认 0.8
	Settings.bOverride_LocalExposureShadowContrastScale = true; // 暗部对比度
	Settings.LocalExposureShadowContrastScale = 1.0f; // 项目默认 0.8
	Settings.bOverride_LocalExposureDetailStrength = true; // 细节强度
	Settings.LocalExposureDetailStrength = 1.0f; // 显式默认
}

void AAtmosphereLabRig::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplySettings();
}

void AAtmosphereLabRig::ApplySettings()
{
	Sun->SetWorldRotation(FRotator(-FMath::Clamp(SunElevation, -90.0f, 90.0f), SunAzimuth, 0.0f)); // 这里之所以 SunElevation 取负值，是因为它表示太阳在地平线上方多高，而方向光的 Pitch 表示阳光朝哪个方向传播。
	Sun->SetIntensity(FMath::Max(SunLux, 0.0f)); // 约束传入值

	const float ExposureEV = FMath::Clamp(FixedEV100, -10.0f, 20.0f);
	// 锁定曝光，方便对照
	Exposure->Settings.AutoExposureMinBrightness = ExposureEV;
	Exposure->Settings.AutoExposureMaxBrightness = ExposureEV;
	
	// L2 new
	Fog->SetFogDensity(FMath::Clamp(FogDensity, 0.0f, 10.0f));
	
		
}
