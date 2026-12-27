#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputCoreTypes.h"
#include "HotelPlayerCharacter.generated.h"

class UCameraComponent;
class UHotelInteractionComponent;
class UInputComponent;

/**
 * Personagem em primeira pessoa do Hotel Vespera (Fase 1).
 * Usa input classico (DefaultInput.ini), camera na altura dos olhos
 * e componente de interacao por line trace.
 */
UCLASS()
class HOTELVESPERA_API AHotelPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHotelPlayerCharacter();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintPure, Category = "Hotel|Player")
	UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }

	UFUNCTION(BlueprintPure, Category = "Hotel|Player")
	UHotelInteractionComponent* GetInteractionComponent() const { return InteractionComponent; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|Player")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|Player")
	TObjectPtr<UHotelInteractionComponent> InteractionComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hotel|Player")
	float EyeHeightOffset = 64.0f;

	/** Distancia maxima (em pixels de tela) para um toque contar como toque curto de interacao. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hotel|Player|Mobile", meta = (ClampMin = "0.0"))
	float TouchTapMaxDistance = 60.0f;

private:
	void MoveForward(float Value);
	void MoveRight(float Value);
	void OnInteractPressed();
	void OnTouchPressed(ETouchIndex::Type FingerIndex, FVector Location);
	void OnTouchReleased(ETouchIndex::Type FingerIndex, FVector Location);

	FVector ActiveTouchStart = FVector::ZeroVector;
	bool bTouchTracking = false;
};
