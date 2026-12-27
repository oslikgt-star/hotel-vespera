#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HotelInteractable.generated.h"

class AHotelPlayerCharacter;

UINTERFACE(MinimalAPI, BlueprintType)
class UHotelInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface padrao para qualquer objeto interativo do Hotel Vespera.
 * Permite implementacao tanto em C++ quanto em Blueprints nas fases futuras.
 */
class HOTELVESPERA_API IHotelInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Hotel|Interaction")
	void Interact(AHotelPlayerCharacter* Interactor);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Hotel|Interaction")
	FText GetInteractionText();
};
