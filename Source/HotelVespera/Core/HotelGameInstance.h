#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "HotelGameInstance.generated.h"

/**
 * Estado minimo de sessao do Hotel Vespera para a Fase 1.
 * Mantem apenas a noite atual em memoria, sem sistema de save.
 * A noite e limitada a 1..7 (Noite 7 e o teto; desbloqueio narrativo vira na Fase 5).
 */
UCLASS()
class HOTELVESPERA_API UHotelGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	static constexpr int32 MinNight = 1;
	static constexpr int32 MaxNight = 7; // Teto da Fase 1; desbloqueio real da Noite 7 na Fase 5.

	virtual void Init() override;
	virtual void Shutdown() override;

	UFUNCTION(BlueprintPure, Category = "Hotel|Session")
	int32 GetCurrentNight() const { return CurrentNight; }

	UFUNCTION(BlueprintCallable, Category = "Hotel|Session")
	void SetCurrentNight(int32 NewNight);

	UFUNCTION(BlueprintCallable, Category = "Hotel|Session")
	void AdvanceNight();

	UFUNCTION(BlueprintCallable, Category = "Hotel|Session")
	void ResetSession();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|Session")
	int32 CurrentNight = 1;
};
