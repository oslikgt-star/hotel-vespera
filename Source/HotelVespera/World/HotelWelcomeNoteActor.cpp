#include "World/HotelWelcomeNoteActor.h"
#include "Core/HotelGameInstance.h"
#include "HotelVespera.h"
#include "Player/HotelPlayerCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

AHotelWelcomeNoteActor::AHotelWelcomeNoteActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = SceneRoot;
	SceneRoot->SetMobility(EComponentMobility::Movable);

	// Caixa de colisao somente para trace de visibilidade, facilitando mirar no bilhete.
	// Ajuste: Z=10 com extent Z=10 cobre Z=110 a Z=130 (acima do tampo em Z=110, sem atravessa-lo).
	InteractionBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBounds"));
	InteractionBounds->SetupAttachment(SceneRoot);
	InteractionBounds->SetMobility(EComponentMobility::Movable);
	InteractionBounds->SetBoxExtent(FVector(26.0f, 32.0f, 10.0f));
	InteractionBounds->SetRelativeLocation(FVector(0.0f, 0.0f, 10.0f));
	InteractionBounds->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	InteractionBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionBounds->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	InteractionPrompt = FText::FromString(TEXT("Ler bilhete"));
	NoteMessage = FText::FromString(TEXT("Bem-vindo de volta, senhor. Seu quarto continua reservado."));
}

void AHotelWelcomeNoteActor::BeginPlay()
{
	Super::BeginPlay();
	EnsureVisualsBuilt();
}

void AHotelWelcomeNoteActor::EnsureVisualsBuilt()
{
	if (bVisualsBuilt)
	{
		return;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (!CubeMesh)
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelWelcomeNoteActor: falha ao carregar /Engine/BasicShapes/Cube.Cube."));
		return;
	}

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	if (!BaseMaterial)
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelWelcomeNoteActor: falha ao carregar BasicShapeMaterial; usando material padrao."));
	}

	// Nota: depende de /Engine/BasicShapes/BasicShapeMaterial expor o parametro "Color".
	// Se nao expuser, as superficies ficam na cor padrao e a atmosfera vem da iluminacao.
	UMaterialInterface* BlotterMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.06f, 0.04f, 0.03f, 1.0f));
	UMaterialInterface* PaperMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.92f, 0.86f, 0.71f, 1.0f));
	UMaterialInterface* InkMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.10f, 0.08f, 0.06f, 1.0f));
	UMaterialInterface* SealMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.45f, 0.07f, 0.07f, 1.0f));

	// Base escura sob o bilhete para destacar contraste sobre o balcao.
	AddCubePart(TEXT("NoteBlotter"), CubeMesh, FVector(0.0f, 0.0f, 0.4f), FVector(38.0f, 48.0f, 0.8f), BlotterMat);

	// Folha de papel envelhecido.
	AddCubePart(TEXT("NotePaper"), CubeMesh, FVector(0.0f, 0.0f, 1.5f), FVector(28.0f, 38.0f, 1.4f), PaperMat);

	// Tracos horizontais finos representando linhas escritas a mao.
	AddCubePart(TEXT("InkLine1"), CubeMesh, FVector(7.0f, 0.0f, 2.25f), FVector(1.5f, 26.0f, 0.2f), InkMat);
	AddCubePart(TEXT("InkLine2"), CubeMesh, FVector(2.5f, -1.5f, 2.25f), FVector(1.5f, 23.0f, 0.2f), InkMat);
	AddCubePart(TEXT("InkLine3"), CubeMesh, FVector(-2.0f, 0.5f, 2.25f), FVector(1.5f, 25.0f, 0.2f), InkMat);
	AddCubePart(TEXT("InkLine4"), CubeMesh, FVector(-6.5f, -4.0f, 2.25f), FVector(1.5f, 17.0f, 0.2f), InkMat);

	// Selo de lacre carmesim.
	AddCubePart(TEXT("WaxSeal"), CubeMesh, FVector(-8.5f, 10.5f, 2.35f), FVector(4.8f, 4.8f, 0.5f), SealMat);

	bVisualsBuilt = true;
}

void AHotelWelcomeNoteActor::Interact_Implementation(AHotelPlayerCharacter* Interactor)
{
	const FString TextToShow = NoteMessage.ToString();
	int32 CurrentNight = 1;
	if (const UWorld* World = GetWorld())
	{
		if (const UHotelGameInstance* HotelGI = World->GetGameInstance<UHotelGameInstance>())
		{
			CurrentNight = HotelGI->GetCurrentNight();
		}
	}

	UE_LOG(LogHotelVespera, Log, TEXT("[Noite %d] Bilhete lido por %s: %s"),
		CurrentNight,
		Interactor ? *Interactor->GetName() : TEXT("Desconhecido"),
		*TextToShow);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			NoteMessageKey,
			MessageDurationSeconds,
			FColor(255, 232, 175),
			TextToShow,
			true,
			FVector2D(1.35f, 1.35f));
	}
}

FText AHotelWelcomeNoteActor::GetInteractionText_Implementation()
{
	return InteractionPrompt;
}

UStaticMeshComponent* AHotelWelcomeNoteActor::AddCubePart(
	const FName& ComponentName,
	UStaticMesh* CubeMesh,
	const FVector& LocalCenter,
	const FVector& SizeCm,
	UMaterialInterface* Material)
{
	UStaticMeshComponent* MeshComp = NewObject<UStaticMeshComponent>(this, ComponentName);
	if (!MeshComp)
	{
		return nullptr;
	}

	MeshComp->SetMobility(EComponentMobility::Movable);
	MeshComp->SetupAttachment(SceneRoot);
	MeshComp->SetStaticMesh(CubeMesh);
	MeshComp->SetRelativeLocation(LocalCenter);
	MeshComp->SetRelativeScale3D(SizeCm / 100.0f);

	if (Material)
	{
		MeshComp->SetMaterial(0, Material);
	}

	MeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComp->RegisterComponent();

	GeneratedComponents.Add(MeshComp);
	return MeshComp;
}

UMaterialInterface* AHotelWelcomeNoteActor::CreateColorMaterial(
	UMaterialInterface* BaseMaterial,
	const FLinearColor& Color) const
{
	if (!BaseMaterial)
	{
		return nullptr;
	}

	UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseMaterial, const_cast<AHotelWelcomeNoteActor*>(this));
	if (DynMat)
	{
		DynMat->SetVectorParameterValue(TEXT("Color"), Color);
		return DynMat;
	}

	return BaseMaterial;
}
