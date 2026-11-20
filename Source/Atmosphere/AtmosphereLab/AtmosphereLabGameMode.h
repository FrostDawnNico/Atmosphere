#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "AtmosphereLabGameMode.generated.h"

class AAtmosphereLabRig;

UCLASS()
class ATMOSPHERE_API AAtmosphereLabGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAtmosphereLabGameMode();
};

UCLASS()
class ATMOSPHERE_API AAtmosphereLabPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAtmosphereLabPlayerController();
	const AAtmosphereLabRig* GetLabRig() const;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(Transient)
	TObjectPtr<AAtmosphereLabRig> LabRig;

	void ApplyBaseline();
	void ApplyLowSun();
	void ApplyDistantStart();
	void ApplyPreset(float SunElevation, float AerialStartKm);
};

UCLASS()
class ATMOSPHERE_API AAtmosphereLabHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
