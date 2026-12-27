#include "Core/HotelGameMode.h"
#include "Core/HotelGameInstance.h"
#include "HotelVespera.h"
#include "Player/HotelPlayerCharacter.h"
#include "World/HotelReceptionPlaceholder.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AHotelGameMode::AHotelGameMode()
{
	DefaultPawnClass = AHotelPlayerCharacter::StaticClass();
}

void AHotelGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	if (const UWorld* World = GetWorld())
	{
		if (const UHotelGameInstance* HotelGI = World->GetGameInstance<UHotelGameInstance>())
		{
			UE_LOG(LogHotelVespera, Log, TEXT("HotelGameMode::InitGame - Mapa: %s | Noite atual: %d"),
				*MapName, HotelGI->GetCurrentNight());
		}
		else
		{
			UE_LOG(LogHotelVespera, Warning, TEXT("HotelGameMode::InitGame - GameInstance nao e UHotelGameInstance."));
		}
	}
	else
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelGameMode::InitGame - World nulo; nao foi possivel ler GameInstance."));
	}

	EnsureReceptionEnvironment();
}

void AHotelGameMode::StartPlay()
{
	EnsureReceptionEnvironment();
	Super::StartPlay();
}

AActor* AHotelGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	if (APlayerStart* StartActor = EnsurePlayerStart())
	{
		return StartActor;
	}

	UE_LOG(LogHotelVespera, Warning, TEXT("HotelGameMode::ChoosePlayerStart - Falha ao criar PlayerStart proprio, usando fallback."));
	return Super::ChoosePlayerStart_Implementation(Player);
}

void AHotelGameMode::EnsureReceptionEnvironment()
{
	if (ReceptionActor.IsValid())
	{
		ReceptionActor->EnsureBuilt();
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogHotelVespera, Error, TEXT("HotelGameMode::EnsureReceptionEnvironment - World invalido."));
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AHotelReceptionPlaceholder* SpawnedReception = World->SpawnActor<AHotelReceptionPlaceholder>(
		AHotelReceptionPlaceholder::StaticClass(),
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		SpawnParams);

	if (SpawnedReception)
	{
		ReceptionActor = SpawnedReception;
		SpawnedReception->EnsureBuilt();
		UE_LOG(LogHotelVespera, Log, TEXT("Recepcao provisoria criada em (0, 0, 0)."));
	}
	else
	{
		UE_LOG(LogHotelVespera, Error, TEXT("Falha ao spawnar AHotelReceptionPlaceholder."));
	}
}

APlayerStart* AHotelGameMode::EnsurePlayerStart()
{
	if (SpawnedPlayerStart.IsValid())
	{
		return SpawnedPlayerStart.Get();
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	APlayerStart* NewStart = World->SpawnActor<APlayerStart>(
		APlayerStart::StaticClass(),
		DefaultPlayerStartLocation,
		DefaultPlayerStartRotation,
		SpawnParams);

	if (NewStart)
	{
		NewStart->PlayerStartTag = FName(TEXT("HotelVesperaStart"));
		if (UCapsuleComponent* StartCapsule = NewStart->GetCapsuleComponent())
		{
			StartCapsule->SetMobility(EComponentMobility::Movable);
		}
		SpawnedPlayerStart = NewStart;
		UE_LOG(LogHotelVespera, Log, TEXT("PlayerStart criado em (%s) rotacao (%s)."),
			*DefaultPlayerStartLocation.ToCompactString(),
			*DefaultPlayerStartRotation.ToCompactString());
	}
	else
	{
		UE_LOG(LogHotelVespera, Error, TEXT("Falha ao spawnar APlayerStart."));
	}

	return NewStart;
}
