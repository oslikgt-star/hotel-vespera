#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "HotelInteractionComponent.generated.h"

class AHotelPlayerCharacter;

/**
 * Componente de interacao em primeira pessoa.
 * Executa line trace periodico a partir da camera (timer de 0,1s, sem Tick)
 * para detectar atores que implementam IHotelInteractable.
 */
UCLASS(ClassGroup = (HotelVespera), meta = (BlueprintSpawnableComponent))
class HOTELVESPERA_API UHotelInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHotelInteractionComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Tenta interagir com o alvo atual (realiza um trace imediato se necessario). */
	UFUNCTION(BlueprintCallable, Category = "Hotel|Interaction")
	bool TryInteract();

	UFUNCTION(BlueprintPure, Category = "Hotel|Interaction")
	AActor* GetCurrentInteractableActor() const;

	UFUNCTION(BlueprintPure, Category = "Hotel|Interaction")
	FText GetCurrentInteractionText() const;

	UFUNCTION(BlueprintPure, Category = "Hotel|Interaction")
	bool HasValidTarget() const;

protected:
	/** Alcance maximo do raio de interacao em centimetros (300 cm = 3 m). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Interaction", meta = (ClampMin = "50.0"))
	float InteractionDistance = 300.0f;

	/** Intervalo do timer de atualizacao do alvo em segundos. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Interaction", meta = (ClampMin = "0.02"))
	float TraceIntervalSeconds = 0.1f;

	/** Exibe aviso simples na tela quando um objeto interativo esta na mira. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Interaction")
	bool bShowOnScreenPrompt = true;

private:
	void UpdateInteractionTarget();
	AActor* PerformInteractionTrace() const;
	void UpdatePromptDisplay(AActor* TargetActor);

	UPROPERTY(Transient)
	TWeakObjectPtr<AHotelPlayerCharacter> OwnerCharacter;

	UPROPERTY(Transient)
	TWeakObjectPtr<AActor> CurrentInteractableActor;

	FTimerHandle TraceTimerHandle;

	static constexpr uint64 PromptMessageKey = 2001ULL;
};
