#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HotelGameMode.generated.h"

class AHotelReceptionPlaceholder;
class APlayerStart;

/**
 * GameMode principal da Fase 1.
 * Configura o personagem em primeira pessoa, cria um PlayerStart proprio
 * e monta automaticamente a recepcao provisoria em C++ sem depender de mapa customizado.
 */
UCLASS()
class HOTELVESPERA_API AHotelGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHotelGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void StartPlay() override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

protected:
	/** Posicao inicial segura dentro da recepcao, olhando para o balcao e bilhete (+X). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hotel|Spawn")
	FVector DefaultPlayerStartLocation = FVector(-320.0f, 0.0f, 100.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hotel|Spawn")
	FRotator DefaultPlayerStartRotation = FRotator(0.0f, 0.0f, 0.0f);

private:
	void EnsureReceptionEnvironment();
	APlayerStart* EnsurePlayerStart();

	UPROPERTY(Transient)
	TWeakObjectPtr<AHotelReceptionPlaceholder> ReceptionActor;

	UPROPERTY(Transient)
	TWeakObjectPtr<APlayerStart> SpawnedPlayerStart;
};
