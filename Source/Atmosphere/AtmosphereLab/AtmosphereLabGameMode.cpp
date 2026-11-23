#include "AtmosphereLabGameMode.h"

#include "Algo/Find.h"
#include "AtmosphereLabCharacter.h"
#include "AtmosphereLabRig.h"
#include "Camera/CameraActor.h"
#include "Components/InputComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerStart.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	struct FLabCameraBinding
	{
		FKey Key;
		FName Tag;
		const TCHAR* DisplayName;
	};

	const FLabCameraBinding LabCameras[] = {
		{ EKeys::Zero, FName(TEXT("AtmosphereLabCamera")), TEXT("Aerial") },
		{ EKeys::One, FName(TEXT("AtmosphereLabOverview")), TEXT("Overview") },
		{ EKeys::Two, FName(TEXT("AtmosphereLabShadows")), TEXT("Shadows") },
		{ EKeys::Three, FName(TEXT("AtmosphereLabHorizon")), TEXT("Horizon") },
	};

	constexpr float BaselineSunElevation = 25.0f;
	constexpr float LowSunElevation = 8.0f;
	constexpr float BaselineEV100 = 15.0f;
	constexpr float BrighterEV100 = 13.0f;
	constexpr float BaselineAerialStartKm = 0.1f;
	constexpr float DistantAerialStartKm = 10.0f;
	constexpr float WalkLookScale = 1.5f;
	const FName WalkStartTag(TEXT("AtmosphereLabWalkStart"));

	APlayerStart* FindWalkStart(UWorld* World)
	{
		for (TActorIterator<APlayerStart> Start(World); Start; ++Start)
		{
			if (Start->PlayerStartTag == WalkStartTag)
			{
				return *Start;
			}
		}
		return nullptr;
	}
}

AAtmosphereLabGameMode::AAtmosphereLabGameMode()
{
	PlayerControllerClass = AAtmosphereLabPlayerController::StaticClass();
	HUDClass = AAtmosphereLabHUD::StaticClass();
	DefaultPawnClass = AAtmosphereLabCharacter::StaticClass();
}

AActor* AAtmosphereLabGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	if (APlayerStart* Start = FindWalkStart(GetWorld()))
	{
		return Start;
	}
	return Super::ChoosePlayerStart_Implementation(Player);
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
	ResetLab();
}

void AAtmosphereLabPlayerController::OnPossess(APawn* PawnToPossess)
{
	Super::OnPossess(PawnToPossess);
	if (AAtmosphereLabCharacter* WalkPawn = GetPawn<AAtmosphereLabCharacter>())
	{
		SetViewTarget(WalkPawn);
	}
}

void AAtmosphereLabPlayerController::SelectLabCamera(FKey Key)
{
	const FLabCameraBinding* Binding = Algo::FindBy(LabCameras, Key, &FLabCameraBinding::Key);
	if (!Binding)
	{
		return;
	}

	for (TActorIterator<ACameraActor> Camera(GetWorld()); Camera; ++Camera)
	{
		if (Camera->ActorHasTag(Binding->Tag))
		{
			if (AAtmosphereLabCharacter* WalkPawn = GetWalkingCharacter())
			{
				WalkPawn->GetCharacterMovement()->StopMovementImmediately();
			}
			SetViewTarget(*Camera);
			return;
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("Atmosphere Lab could not find a CameraActor tagged %s."), *Binding->Tag.ToString());
}

void AAtmosphereLabPlayerController::SelectWalkCamera()
{
	if (AAtmosphereLabCharacter* WalkPawn = GetPawn<AAtmosphereLabCharacter>())
	{
		SetViewTarget(WalkPawn);
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Atmosphere Lab could not find a possessed walk character."));
}

void AAtmosphereLabPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	for (const FLabCameraBinding& Camera : LabCameras)
	{
		InputComponent->BindKey(Camera.Key, IE_Pressed, this, &AAtmosphereLabPlayerController::SelectLabCamera);
	}
	InputComponent->BindKey(EKeys::Four, IE_Pressed, this, &AAtmosphereLabPlayerController::SelectWalkCamera);
	InputComponent->BindKey(EKeys::Five, IE_Pressed, this, &AAtmosphereLabPlayerController::SetHighSun);
	InputComponent->BindKey(EKeys::Six, IE_Pressed, this, &AAtmosphereLabPlayerController::SetLowSun);
	InputComponent->BindKey(EKeys::Seven, IE_Pressed, this, &AAtmosphereLabPlayerController::ToggleSkyLight);
	InputComponent->BindKey(EKeys::Eight, IE_Pressed, this, &AAtmosphereLabPlayerController::ToggleExposure);
	InputComponent->BindKey(EKeys::Nine, IE_Pressed, this, &AAtmosphereLabPlayerController::ToggleAerialStart);
	InputComponent->BindKey(EKeys::R, IE_Pressed, this, &AAtmosphereLabPlayerController::ResetLab);
	InputComponent->BindKey(EKeys::H, IE_Pressed, this, &AAtmosphereLabPlayerController::ToggleLabHUD);
	InputComponent->BindAxisKey(EKeys::MouseX, this, &AAtmosphereLabPlayerController::TurnWalkCamera);
	InputComponent->BindAxisKey(EKeys::MouseY, this, &AAtmosphereLabPlayerController::PitchWalkCamera);
}

AAtmosphereLabCharacter* AAtmosphereLabPlayerController::GetWalkingCharacter() const
{
	AAtmosphereLabCharacter* WalkPawn = GetPawn<AAtmosphereLabCharacter>();
	return IsValid(WalkPawn) && GetViewTarget() == WalkPawn ? WalkPawn : nullptr;
}

void AAtmosphereLabPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	AAtmosphereLabCharacter* WalkPawn = GetWalkingCharacter();
	if (!WalkPawn || IsMoveInputIgnored())
	{
		return;
	}

	const FVector2D Input(
		int32(IsInputKeyDown(EKeys::W)) - int32(IsInputKeyDown(EKeys::S)),
		int32(IsInputKeyDown(EKeys::D)) - int32(IsInputKeyDown(EKeys::A)));
	const FVector2D Direction = Input.GetClampedToMaxSize(1.0);
	const FRotator YawOnly(0.0, GetControlRotation().Yaw, 0.0);
	const FVector Move = YawOnly.RotateVector(FVector(Direction.X, Direction.Y, 0.0));
	WalkPawn->AddMovementInput(Move);
}

void AAtmosphereLabPlayerController::TurnWalkCamera(float Value)
{
	if (GetWalkingCharacter() && !IsLookInputIgnored())
	{
		RotationInput.Yaw += Value * WalkLookScale;
	}
}

void AAtmosphereLabPlayerController::PitchWalkCamera(float Value)
{
	if (GetWalkingCharacter() && !IsLookInputIgnored())
	{
		RotationInput.Pitch += Value * WalkLookScale;
	}
}

const AAtmosphereLabRig* AAtmosphereLabPlayerController::GetLabRig() const
{
	return IsValid(LabRig) ? LabRig.Get() : nullptr;
}

const TCHAR* AAtmosphereLabPlayerController::GetLabCameraName() const
{
	if (GetWalkingCharacter())
	{
		return TEXT("Walk");
	}
	const AActor* View = GetViewTarget();
	if (IsValid(View))
	{
		const FLabCameraBinding* Binding = Algo::FindByPredicate(LabCameras, [View](const FLabCameraBinding& Camera)
		{
			return View->ActorHasTag(Camera.Tag);
		});
		if (Binding)
		{
			return Binding->DisplayName;
		}
	}
	return TEXT("Unassigned");
}

void AAtmosphereLabPlayerController::ResetLab()
{
	if (IsValid(LabRig))
	{
		LabRig->SunElevation = BaselineSunElevation;
		LabRig->FixedEV100 = BaselineEV100;
		LabRig->ApplySettings();
		LabRig->SkyLight->SetVisibility(true);
		LabRig->SkyAtmosphere->SetAerialPerspectiveStartDepth(BaselineAerialStartKm);
	}
	if (AAtmosphereLabCharacter* WalkPawn = GetPawn<AAtmosphereLabCharacter>())
	{
		if (const APlayerStart* Start = FindWalkStart(GetWorld()))
		{
			const FRotator SpawnRotation = Start->GetActorRotation();
			WalkPawn->GetCharacterMovement()->StopMovementImmediately();
			if (WalkPawn->TeleportTo(Start->GetActorLocation(), SpawnRotation))
			{
				SetControlRotation(SpawnRotation);
				RotationInput = FRotator::ZeroRotator;
			}
		}
		SetViewTarget(WalkPawn);
	}
}

void AAtmosphereLabPlayerController::SetHighSun()
{
	SetSunElevation(BaselineSunElevation);
}

void AAtmosphereLabPlayerController::SetLowSun()
{
	SetSunElevation(LowSunElevation);
}

void AAtmosphereLabPlayerController::SetSunElevation(float Elevation)
{
	if (IsValid(LabRig))
	{
		LabRig->SunElevation = Elevation;
		LabRig->ApplySettings();
	}
}

void AAtmosphereLabPlayerController::ToggleSkyLight()
{
	if (IsValid(LabRig))
	{
		USkyLightComponent* SkyLight = LabRig->SkyLight;
		SkyLight->SetVisibility(!SkyLight->IsVisible());
	}
}

void AAtmosphereLabPlayerController::ToggleExposure()
{
	if (IsValid(LabRig))
	{
		const bool bAtBaseline = FMath::IsNearlyEqual(LabRig->FixedEV100, BaselineEV100);
		LabRig->FixedEV100 = bAtBaseline ? BrighterEV100 : BaselineEV100;
		LabRig->ApplySettings();
	}
}

void AAtmosphereLabPlayerController::ToggleAerialStart()
{
	if (IsValid(LabRig))
	{
		USkyAtmosphereComponent* Sky = LabRig->SkyAtmosphere;
		const bool bAtBaseline = FMath::IsNearlyEqual(Sky->AerialPerspectiveStartDepth, BaselineAerialStartKm);
		Sky->SetAerialPerspectiveStartDepth(bAtBaseline ? DistantAerialStartKm : BaselineAerialStartKm);
	}
}

void AAtmosphereLabPlayerController::ToggleLabHUD()
{
	if (AHUD* LabHUD = GetHUD())
	{
		LabHUD->ShowHUD();
	}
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
	DrawRect(FLinearColor(0.014f, 0.024f, 0.036f, 0.9f), 16 * Scale, 16 * Scale, 676 * Scale, 114 * Scale);
	DrawText(
		FString::Printf(TEXT("Sun %.0f deg  |  Azimuth %.0f deg  |  %.0f lux  |  EV100 %.1f"),
			Rig->SunElevation, Rig->SunAzimuth, Rig->SunLux, Rig->FixedEV100),
		FLinearColor::White, 28 * Scale, 27 * Scale, GEngine->GetMediumFont(), Scale);
	DrawText(
		FString::Printf(TEXT("View %s  |  Aerial start %.1f km  |  Sky light %s"), Controller->GetLabCameraName(),
			Rig->SkyAtmosphere->AerialPerspectiveStartDepth, Rig->SkyLight->IsVisible() ? TEXT("on") : TEXT("off")),
		FLinearColor(0.67f, 0.86f, 1.0f), 28 * Scale, 52 * Scale, GEngine->GetMediumFont(), Scale);
	DrawText(TEXT("0  Aerial     1  Overview     2  Shadows     3  Horizon     4  Walk (WASD + mouse)"),
		FLinearColor::White, 28 * Scale, 79 * Scale, GEngine->GetSmallFont(), Scale);
	DrawText(TEXT("5  Sun 25 deg     6  Sun 8 deg     7  Sky light     8  Exposure     9  Aerial depth     R  Reset     H  HUD"),
		FLinearColor::White, 28 * Scale, 101 * Scale, GEngine->GetSmallFont(), Scale);
}
