#include "AtmosphereLabGameMode.h"

#include "AtmosphereLabRig.h"
#include "Camera/CameraActor.h"
#include "Components/InputComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	const FName LabCameraTag(TEXT("AtmosphereLabCamera"));
	constexpr float BaselineSunElevation = 25.0f;
	constexpr float BaselineAerialStartKm = 0.1f;
}

AAtmosphereLabGameMode::AAtmosphereLabGameMode()
{
	PlayerControllerClass = AAtmosphereLabPlayerController::StaticClass();
	HUDClass = AAtmosphereLabHUD::StaticClass();
	DefaultPawnClass = nullptr;
}

AAtmosphereLabPlayerController::AAtmosphereLabPlayerController()
{
	bAutoManageActiveCameraTarget = false;
}

void AAtmosphereLabPlayerController::BeginPlay()
{
	Super::BeginPlay();

	LabRig = Cast<AAtmosphereLabRig>(UGameplayStatics::GetActorOfClass(this, AAtmosphereLabRig::StaticClass()));
	if (!LabRig)
	{
		UE_LOG(LogTemp, Error, TEXT("Atmosphere Lab requires an AtmosphereLabRig in the level."));
	}
	ApplyBaseline();

	for (TActorIterator<ACameraActor> Camera(GetWorld()); Camera; ++Camera)
	{
		if (Camera->ActorHasTag(LabCameraTag))
		{
			SetViewTarget(*Camera);
			return;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("Atmosphere Lab requires a CameraActor tagged AtmosphereLabCamera."));
}

void AAtmosphereLabPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::One, IE_Pressed, this, &AAtmosphereLabPlayerController::ApplyBaseline);
	InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &AAtmosphereLabPlayerController::ApplyLowSun);
	InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &AAtmosphereLabPlayerController::ApplyDistantStart);
	InputComponent->BindKey(EKeys::R, IE_Pressed, this, &AAtmosphereLabPlayerController::ApplyBaseline);
}

const AAtmosphereLabRig* AAtmosphereLabPlayerController::GetLabRig() const
{
	return IsValid(LabRig) ? LabRig.Get() : nullptr;
}

void AAtmosphereLabPlayerController::ApplyBaseline()
{
	ApplyPreset(BaselineSunElevation, BaselineAerialStartKm);
}

void AAtmosphereLabPlayerController::ApplyLowSun()
{
	ApplyPreset(8.0f, BaselineAerialStartKm);
}

void AAtmosphereLabPlayerController::ApplyDistantStart()
{
	ApplyPreset(BaselineSunElevation, 10.0f);
}

void AAtmosphereLabPlayerController::ApplyPreset(float SunElevation, float AerialStartKm)
{
	if (!IsValid(LabRig))
	{
		return;
	}

	LabRig->SunElevation = SunElevation;
	LabRig->ApplySettings();
	LabRig->SkyAtmosphere->SetAerialPerspectiveStartDepth(AerialStartKm);
}

void AAtmosphereLabHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas || !GEngine)
	{
		return;
	}

	const auto* Controller = Cast<AAtmosphereLabPlayerController>(GetOwningPlayerController());
	const AAtmosphereLabRig* Rig = Controller ? Controller->GetLabRig() : nullptr;
	if (!Rig)
	{
		DrawText(TEXT("Atmosphere Lab requires a rig in the level."), FLinearColor::White, 24, 24, GEngine->GetSmallFont());
		return;
	}

	const float Scale = FMath::Min(Canvas->ClipX / 760.0f, 1.0f);
	DrawRect(FLinearColor(0.014f, 0.024f, 0.036f, 0.9f), 16 * Scale, 16 * Scale, 676 * Scale, 92 * Scale);
	DrawText(
		FString::Printf(TEXT("Sun %.0f deg  |  Azimuth %.0f deg  |  %.0f lux  |  EV100 %.1f"),
			Rig->SunElevation, Rig->SunAzimuth, Rig->SunLux, Rig->FixedEV100),
		FLinearColor::White, 28 * Scale, 27 * Scale, GEngine->GetMediumFont(), Scale);
	DrawText(
		FString::Printf(TEXT("Aerial start %.1f km  |  Sky light %s"), Rig->SkyAtmosphere->AerialPerspectiveStartDepth,
			Rig->SkyLight->IsVisible() ? TEXT("on") : TEXT("off")),
		FLinearColor(0.67f, 0.86f, 1.0f), 28 * Scale, 52 * Scale, GEngine->GetMediumFont(), Scale);
	DrawText(TEXT("1  Baseline     2  Low sun     3  Aerial start 10 km     R  Reset"),
		FLinearColor::White, 28 * Scale, 79 * Scale, GEngine->GetSmallFont(), Scale);
}
