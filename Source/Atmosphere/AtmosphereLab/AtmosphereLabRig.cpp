#include "AtmosphereLabRig.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"

AAtmosphereLabRig::AAtmosphereLabRig()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	RootComponent->SetMobility(EComponentMobility::Movable);

	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	SkyAtmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	Exposure = CreateDefaultSubobject<UPostProcessComponent>(TEXT("Exposure"));

	Sun->SetupAttachment(RootComponent);
	SkyAtmosphere->SetupAttachment(RootComponent);
	SkyLight->SetupAttachment(RootComponent);
	Exposure->SetupAttachment(RootComponent);

	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetAtmosphereSunLight(true);
	SkyLight->SetMobility(EComponentMobility::Movable);
	SkyLight->SetRealTimeCaptureEnabled(true);

	Exposure->bUnbound = true;
	Exposure->Priority = 100.0f;
	auto& Settings = Exposure->Settings;
	Settings.bOverride_AutoExposureMinBrightness = true;
	Settings.bOverride_AutoExposureMaxBrightness = true;
	Settings.bOverride_AutoExposureBias = true;
	Settings.AutoExposureBias = 0.0f;
	Settings.bOverride_LocalExposureMethod = true;
	Settings.LocalExposureMethod = ELocalExposureMethod::Bilateral;
	Settings.bOverride_LocalExposureHighlightContrastScale = true;
	Settings.LocalExposureHighlightContrastScale = 1.0f;
	Settings.bOverride_LocalExposureShadowContrastScale = true;
	Settings.LocalExposureShadowContrastScale = 1.0f;
	Settings.bOverride_LocalExposureDetailStrength = true;
	Settings.LocalExposureDetailStrength = 1.0f;
}

void AAtmosphereLabRig::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplySettings();
}

void AAtmosphereLabRig::ApplySettings()
{
	Sun->SetWorldRotation(FRotator(-FMath::Clamp(SunElevation, -90.0f, 90.0f), SunAzimuth, 0.0f));
	Sun->SetIntensity(FMath::Max(SunLux, 0.0f));

	const float ExposureEV = FMath::Clamp(FixedEV100, -10.0f, 20.0f);
	Exposure->Settings.AutoExposureMinBrightness = ExposureEV;
	Exposure->Settings.AutoExposureMaxBrightness = ExposureEV;
}
