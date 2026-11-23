#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "AtmosphereLabGameMode.generated.h"

class AAtmosphereLabCharacter;
class AAtmosphereLabRig;

UCLASS()
class ATMOSPHERE_API AAtmosphereLabGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAtmosphereLabGameMode();

protected:
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
};

UCLASS()
class ATMOSPHERE_API AAtmosphereLabPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAtmosphereLabPlayerController();
	const AAtmosphereLabRig* GetLabRig() const;
	const TCHAR* GetLabCameraName() const;

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* PawnToPossess) override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;

private:
	UPROPERTY(Transient)
	TObjectPtr<AAtmosphereLabRig> LabRig;

	AAtmosphereLabCharacter* GetWalkingCharacter() const;
	void SelectLabCamera(FKey Key);
	void SelectWalkCamera();
	void TurnWalkCamera(float Value);
	void PitchWalkCamera(float Value);
	void ResetLab();
	void SetHighSun();
	void SetLowSun();
	void SetSunElevation(float Elevation);
	void ToggleSkyLight();
	void ToggleExposure();
	void ToggleAerialStart();
	void ToggleLabHUD();
};

UCLASS()
class ATMOSPHERE_API AAtmosphereLabHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
