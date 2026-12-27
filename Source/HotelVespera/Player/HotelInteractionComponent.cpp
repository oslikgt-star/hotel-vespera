#include "Player/HotelInteractionComponent.h"
#include "Player/HotelInteractable.h"
#include "Player/HotelPlayerCharacter.h"
#include "HotelVespera.h"
#include "Camera/CameraComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/Engine.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

UHotelInteractionComponent::UHotelInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHotelInteractionComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<AHotelPlayerCharacter>(GetOwner());
	if (!OwnerCharacter.IsValid())
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelInteractionComponent deve ser anexado a um AHotelPlayerCharacter."));
		return;
	}

	if (UWorld* World = GetWorld())
	{
		const float SafeInterval = FMath::Max(0.02f, TraceIntervalSeconds);
		World->GetTimerManager().SetTimer(
			TraceTimerHandle,
			this,
			&UHotelInteractionComponent::UpdateInteractionTarget,
			SafeInterval,
			true);
	}
}

void UHotelInteractionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TraceTimerHandle);
	}

	if (GEngine && bShowOnScreenPrompt)
	{
		GEngine->RemoveOnScreenDebugMessage(PromptMessageKey);
	}

	CurrentInteractableActor.Reset();
	OwnerCharacter.Reset();

	Super::EndPlay(EndPlayReason);
}

bool UHotelInteractionComponent::TryInteract()
{
	if (!OwnerCharacter.IsValid())
	{
		return false;
	}

	if (!CurrentInteractableActor.IsValid())
	{
		UpdateInteractionTarget();
	}

	AActor* TargetActor = CurrentInteractableActor.Get();
	if (!IsValid(TargetActor) || !TargetActor->Implements<UHotelInteractable>())
	{
		return false;
	}

	IHotelInteractable::Execute_Interact(TargetActor, OwnerCharacter.Get());
	return true;
}

AActor* UHotelInteractionComponent::GetCurrentInteractableActor() const
{
	return CurrentInteractableActor.Get();
}

FText UHotelInteractionComponent::GetCurrentInteractionText() const
{
	AActor* TargetActor = CurrentInteractableActor.Get();
	if (IsValid(TargetActor) && TargetActor->Implements<UHotelInteractable>())
	{
		return IHotelInteractable::Execute_GetInteractionText(TargetActor);
	}

	return FText::GetEmpty();
}

bool UHotelInteractionComponent::HasValidTarget() const
{
	AActor* TargetActor = CurrentInteractableActor.Get();
	return IsValid(TargetActor) && TargetActor->Implements<UHotelInteractable>();
}

void UHotelInteractionComponent::UpdateInteractionTarget()
{
	AActor* HitInteractable = PerformInteractionTrace();
	CurrentInteractableActor = HitInteractable;
	UpdatePromptDisplay(HitInteractable);
}

AActor* UHotelInteractionComponent::PerformInteractionTrace() const
{
	UWorld* World = GetWorld();
	AHotelPlayerCharacter* Character = OwnerCharacter.Get();
	if (!World || !IsValid(Character))
	{
		return nullptr;
	}

	const UCameraComponent* Camera = Character->GetFirstPersonCamera();
	if (!Camera)
	{
		return nullptr;
	}

	const FVector TraceStart = Camera->GetComponentLocation();
	const FVector TraceEnd = TraceStart + (Camera->GetForwardVector() * FMath::Max(50.0f, InteractionDistance));

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(HotelInteractionTrace), false, Character);
	FHitResult HitResult;

	const bool bHit = World->LineTraceSingleByChannel(
		HitResult,
		TraceStart,
		TraceEnd,
		ECC_Visibility,
		QueryParams);

	if (!bHit)
	{
		return nullptr;
	}

	AActor* HitActor = HitResult.GetActor();
	if (IsValid(HitActor) && HitActor->Implements<UHotelInteractable>())
	{
		return HitActor;
	}

	return nullptr;
}

void UHotelInteractionComponent::UpdatePromptDisplay(AActor* TargetActor)
{
	if (!bShowOnScreenPrompt || !GEngine)
	{
		return;
	}

	if (IsValid(TargetActor) && TargetActor->Implements<UHotelInteractable>())
	{
		const FText ActionText = IHotelInteractable::Execute_GetInteractionText(TargetActor);
#if PLATFORM_ANDROID
		const FString Prompt = FString::Printf(TEXT("Toque para interagir: %s"), *ActionText.ToString());
#else
		const FString Prompt = FString::Printf(TEXT("[E] %s"), *ActionText.ToString());
#endif
		const float SafeDuration = FMath::Max(0.2f, TraceIntervalSeconds * 2.5f);
		GEngine->AddOnScreenDebugMessage(
			PromptMessageKey,
			SafeDuration,
			FColor(255, 224, 160),
			Prompt,
			true,
			FVector2D(1.15f, 1.15f));
	}
	else
	{
		GEngine->RemoveOnScreenDebugMessage(PromptMessageKey);
	}
}
