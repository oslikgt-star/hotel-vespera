#include "Core/HotelGameInstance.h"
#include "HotelVespera.h"

void UHotelGameInstance::Init()
{
	Super::Init();
	CurrentNight = FMath::Clamp(CurrentNight, MinNight, MaxNight);
	UE_LOG(LogHotelVespera, Log, TEXT("HotelGameInstance inicializada. Noite atual: %d (teto: %d)"), CurrentNight, MaxNight);
}

void UHotelGameInstance::Shutdown()
{
	UE_LOG(LogHotelVespera, Log, TEXT("HotelGameInstance encerrada. Ultima noite ativa: %d"), CurrentNight);
	Super::Shutdown();
}

void UHotelGameInstance::SetCurrentNight(int32 NewNight)
{
	const int32 ClampedNight = FMath::Clamp(NewNight, MinNight, MaxNight);
	if (ClampedNight != NewNight)
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("SetCurrentNight: valor %d fora do intervalo [%d,%d]; clamped para %d."), NewNight, MinNight, MaxNight, ClampedNight);
	}
	if (CurrentNight != ClampedNight)
	{
		CurrentNight = ClampedNight;
		UE_LOG(LogHotelVespera, Log, TEXT("Noite atual alterada para: %d"), CurrentNight);
	}
}

void UHotelGameInstance::AdvanceNight()
{
	if (CurrentNight >= MaxNight)
	{
		UE_LOG(LogHotelVespera, Log, TEXT("AdvanceNight: ja estamos na Noite %d (teto). Desbloqueio da Noite 7 sera tratado na Fase 5; nenhuma avancada."), CurrentNight);
		return;
	}
	++CurrentNight;
	UE_LOG(LogHotelVespera, Log, TEXT("Sessao avancou para a noite: %d"), CurrentNight);
}

void UHotelGameInstance::ResetSession()
{
	CurrentNight = MinNight;
	UE_LOG(LogHotelVespera, Log, TEXT("Sessao reiniciada. Noite atual: %d"), CurrentNight);
}
