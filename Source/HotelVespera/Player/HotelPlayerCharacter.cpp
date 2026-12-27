#include "Player/HotelPlayerCharacter.h"
#include "Player/HotelInteractionComponent.h"
#include "HotelVespera.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AHotelPlayerCharacter::AHotelPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, EyeHeightOffset));
	FirstPersonCamera->bUsePawnControlRotation = true;

	InteractionComponent = CreateDefaultSubobject<UHotelInteractionComponent>(TEXT("InteractionComponent"));

	// Sem mesh visivel necessario na Fase 1.
	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetHiddenInGame(true);
		CharacterMesh->SetVisibility(false, true);
		CharacterMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->bOrientRotationToMovement = false;
		Movement->MaxWalkSpeed = 360.0f;
		Movement->JumpZVelocity = 380.0f;
		Movement->AirControl = 0.2f;
	}
}

void AHotelPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (!PlayerInputComponent)
	{
		UE_LOG(LogHotelVespera, Error, TEXT("HotelPlayerCharacter::SetupPlayerInputComponent - PlayerInputComponent nulo."));
		return;
	}

	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AHotelPlayerCharacter::OnInteractPressed);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AHotelPlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AHotelPlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);

	// Android/mobile: toque fora das areas dos joysticks virtuais conta como interacao.
	PlayerInputComponent->BindTouch(IE_Pressed, this, &AHotelPlayerCharacter::OnTouchPressed);
	PlayerInputComponent->BindTouch(IE_Released, this, &AHotelPlayerCharacter::OnTouchReleased);
}

void AHotelPlayerCharacter::MoveForward(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void AHotelPlayerCharacter::MoveRight(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void AHotelPlayerCharacter::OnInteractPressed()
{
	if (InteractionComponent)
	{
		InteractionComponent->TryInteract();
	}
}

void AHotelPlayerCharacter::OnTouchPressed(ETouchIndex::Type FingerIndex, FVector Location)
{
	if (FingerIndex == ETouchIndex::Touch1)
	{
		ActiveTouchStart = Location;
		bTouchTracking = true;
	}
}

void AHotelPlayerCharacter::OnTouchReleased(ETouchIndex::Type FingerIndex, FVector Location)
{
	if (FingerIndex != ETouchIndex::Touch1 || !bTouchTracking)
	{
		return;
	}

	bTouchTracking = false;
	const float MaxDistance = FMath::Max(0.0f, TouchTapMaxDistance);
	if (FVector::DistSquared(ActiveTouchStart, Location) <= FMath::Square(MaxDistance))
	{
		OnInteractPressed();
	}
}
