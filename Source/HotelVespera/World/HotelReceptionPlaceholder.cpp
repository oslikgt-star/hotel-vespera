#include "World/HotelReceptionPlaceholder.h"
#include "HotelVespera.h"
#include "World/HotelWelcomeNoteActor.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

AHotelReceptionPlaceholder::AHotelReceptionPlaceholder()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = SceneRoot;
	SceneRoot->SetMobility(EComponentMobility::Movable);
}

void AHotelReceptionPlaceholder::BeginPlay()
{
	Super::BeginPlay();
	EnsureBuilt();
}

void AHotelReceptionPlaceholder::EnsureBuilt()
{
	if (bIsBuilt)
	{
		return;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (!CubeMesh)
	{
		UE_LOG(LogHotelVespera, Error, TEXT("HotelReceptionPlaceholder: falha critica ao carregar /Engine/BasicShapes/Cube.Cube."));
		return;
	}

	UStaticMesh* CylinderMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (!CylinderMesh)
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelReceptionPlaceholder: Cylinder nao encontrado; usando Cube para luminarias."));
		CylinderMesh = CubeMesh;
	}

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	if (!BaseMaterial)
	{
		UE_LOG(LogHotelVespera, Warning, TEXT("HotelReceptionPlaceholder: BasicShapeMaterial nao encontrado; usando material padrao."));
	}

	// Paleta provisoria quente e melancolica para o lobby do Hotel Vespera.
	// Nota: a paleta depende de /Engine/BasicShapes/BasicShapeMaterial expor o parametro "Color".
	// Se o material do motor nao expuser esse parametro, as formas ficam na cor padrao e a atmosfera vem da iluminacao (nao e erro de compilacao).
	UMaterialInterface* FloorMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.11f, 0.08f, 0.06f, 1.0f));
	UMaterialInterface* WallMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.24f, 0.19f, 0.14f, 1.0f));
	UMaterialInterface* CeilingMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.17f, 0.14f, 0.11f, 1.0f));
	UMaterialInterface* DarkWoodMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.09f, 0.05f, 0.03f, 1.0f));
	UMaterialInterface* CounterTopMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.15f, 0.11f, 0.08f, 1.0f));
	UMaterialInterface* BrassMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.58f, 0.42f, 0.16f, 1.0f));
	UMaterialInterface* RugMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.32f, 0.07f, 0.07f, 1.0f));
	UMaterialInterface* RugTrimMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.48f, 0.34f, 0.13f, 1.0f));
	UMaterialInterface* BookMatA = CreateColorMaterial(BaseMaterial, FLinearColor(0.12f, 0.17f, 0.14f, 1.0f));
	UMaterialInterface* BookMatB = CreateColorMaterial(BaseMaterial, FLinearColor(0.28f, 0.11f, 0.09f, 1.0f));
	UMaterialInterface* FixtureMat = CreateColorMaterial(BaseMaterial, FLinearColor(0.14f, 0.10f, 0.05f, 1.0f));
	UMaterialInterface* LampGlowMat = CreateColorMaterial(BaseMaterial, FLinearColor(1.0f, 0.80f, 0.42f, 1.0f));

	BuildStructure(CubeMesh, FloorMat, WallMat, CeilingMat, DarkWoodMat);
	BuildReceptionFurniture(CubeMesh, DarkWoodMat, CounterTopMat, BrassMat, RugMat, RugTrimMat, BookMatA, BookMatB);
	BuildLighting(CubeMesh, CylinderMesh, FixtureMat, LampGlowMat);
	SpawnWelcomeNote();

	bIsBuilt = true;
	UE_LOG(LogHotelVespera, Log, TEXT("HotelReceptionPlaceholder montada com %d componentes."), GeneratedComponents.Num());
}

AHotelWelcomeNoteActor* AHotelReceptionPlaceholder::GetWelcomeNoteActor() const
{
	return SpawnedNoteActor.Get();
}

void AHotelReceptionPlaceholder::BuildStructure(
	UStaticMesh* CubeMesh,
	UMaterialInterface* FloorMat,
	UMaterialInterface* WallMat,
	UMaterialInterface* CeilingMat,
	UMaterialInterface* DarkWoodMat)
{
	const float OuterSpanX = (RoomHalfLengthX + WallThickness) * 2.0f;
	const float OuterSpanY = (RoomHalfWidthY + WallThickness) * 2.0f;
	const float InnerSpanX = RoomHalfLengthX * 2.0f;

	// Piso (topo em Z = 0) e teto (face inferior em Z = 400).
	CreateStaticPart(TEXT("Floor"), CubeMesh, FVector(0.0f, 0.0f, -WallThickness * 0.5f),
		FVector(OuterSpanX, OuterSpanY, WallThickness), FRotator::ZeroRotator, FloorMat, true);

	CreateStaticPart(TEXT("Ceiling"), CubeMesh, FVector(0.0f, 0.0f, RoomHeightZ + WallThickness * 0.5f),
		FVector(OuterSpanX, OuterSpanY, WallThickness), FRotator::ZeroRotator, CeilingMat, true);

	// Quatro paredes externas formando caixa totalmente fechada com colisao.
	CreateStaticPart(TEXT("WallNorth"), CubeMesh, FVector(RoomHalfLengthX + WallThickness * 0.5f, 0.0f, RoomHeightZ * 0.5f),
		FVector(WallThickness, OuterSpanY, RoomHeightZ), FRotator::ZeroRotator, WallMat, true);

	CreateStaticPart(TEXT("WallSouth"), CubeMesh, FVector(-(RoomHalfLengthX + WallThickness * 0.5f), 0.0f, RoomHeightZ * 0.5f),
		FVector(WallThickness, OuterSpanY, RoomHeightZ), FRotator::ZeroRotator, WallMat, true);

	CreateStaticPart(TEXT("WallEast"), CubeMesh, FVector(0.0f, RoomHalfWidthY + WallThickness * 0.5f, RoomHeightZ * 0.5f),
		FVector(InnerSpanX, WallThickness, RoomHeightZ), FRotator::ZeroRotator, WallMat, true);

	CreateStaticPart(TEXT("WallWest"), CubeMesh, FVector(0.0f, -(RoomHalfWidthY + WallThickness * 0.5f), RoomHeightZ * 0.5f),
		FVector(InnerSpanX, WallThickness, RoomHeightZ), FRotator::ZeroRotator, WallMat, true);

	// Vigas transversais no teto e pilastras laterais para dar escala ao ambiente.
	CreateStaticPart(TEXT("CeilingBeamFront"), CubeMesh, FVector(300.0f, 0.0f, RoomHeightZ - 15.0f),
		FVector(30.0f, RoomHalfWidthY * 2.0f, 30.0f), FRotator::ZeroRotator, DarkWoodMat, false);

	CreateStaticPart(TEXT("CeilingBeamBack"), CubeMesh, FVector(-300.0f, 0.0f, RoomHeightZ - 15.0f),
		FVector(30.0f, RoomHalfWidthY * 2.0f, 30.0f), FRotator::ZeroRotator, DarkWoodMat, false);

	CreateStaticPart(TEXT("PilasterEastFront"), CubeMesh, FVector(300.0f, RoomHalfWidthY - 12.0f, RoomHeightZ * 0.5f),
		FVector(32.0f, 24.0f, RoomHeightZ), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("PilasterWestFront"), CubeMesh, FVector(300.0f, -(RoomHalfWidthY - 12.0f), RoomHeightZ * 0.5f),
		FVector(32.0f, 24.0f, RoomHeightZ), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("PilasterEastBack"), CubeMesh, FVector(-300.0f, RoomHalfWidthY - 12.0f, RoomHeightZ * 0.5f),
		FVector(32.0f, 24.0f, RoomHeightZ), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("PilasterWestBack"), CubeMesh, FVector(-300.0f, -(RoomHalfWidthY - 12.0f), RoomHeightZ * 0.5f),
		FVector(32.0f, 24.0f, RoomHeightZ), FRotator::ZeroRotator, DarkWoodMat, true);

	// Porta de entrada simbolica (fechada na Fase 1) atras do ponto de spawn.
	CreateStaticPart(TEXT("EntranceDoorPanel"), CubeMesh, FVector(-RoomHalfLengthX + 6.0f, 0.0f, 120.0f),
		FVector(12.0f, 170.0f, 240.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("EntranceDoorHeader"), CubeMesh, FVector(-RoomHalfLengthX + 10.0f, 0.0f, 248.0f),
		FVector(20.0f, 198.0f, 16.0f), FRotator::ZeroRotator, DarkWoodMat, false);

	CreateStaticPart(TEXT("EntranceDoorTrimLeft"), CubeMesh, FVector(-RoomHalfLengthX + 10.0f, -92.0f, 120.0f),
		FVector(20.0f, 14.0f, 240.0f), FRotator::ZeroRotator, DarkWoodMat, false);

	CreateStaticPart(TEXT("EntranceDoorTrimRight"), CubeMesh, FVector(-RoomHalfLengthX + 10.0f, 92.0f, 120.0f),
		FVector(20.0f, 14.0f, 240.0f), FRotator::ZeroRotator, DarkWoodMat, false);
}

void AHotelReceptionPlaceholder::BuildReceptionFurniture(
	UStaticMesh* CubeMesh,
	UMaterialInterface* DarkWoodMat,
	UMaterialInterface* CounterTopMat,
	UMaterialInterface* BrassMat,
	UMaterialInterface* RugMat,
	UMaterialInterface* RugTrimMat,
	UMaterialInterface* BookMatA,
	UMaterialInterface* BookMatB)
{
	// Tapete central (sem colisao para nao travar o passo do personagem).
	CreateStaticPart(TEXT("EntranceRugBorder"), CubeMesh, FVector(-50.0f, 0.0f, 0.7f),
		FVector(920.0f, 340.0f, 1.4f), FRotator::ZeroRotator, RugTrimMat, false);

	CreateStaticPart(TEXT("EntranceRug"), CubeMesh, FVector(-50.0f, 0.0f, 1.3f),
		FVector(880.0f, 300.0f, 1.6f), FRotator::ZeroRotator, RugMat, false);

	// Balcao de recepcao (topo exatamente em Z = 110.0 cm).
	CreateStaticPart(TEXT("ReceptionCounterBody"), CubeMesh, FVector(480.0f, 0.0f, 51.0f),
		FVector(100.0f, 560.0f, 102.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("ReceptionCounterTop"), CubeMesh, FVector(480.0f, 0.0f, 106.0f),
		FVector(120.0f, 590.0f, 8.0f), FRotator::ZeroRotator, CounterTopMat, true);

	CreateStaticPart(TEXT("CounterFrontKickplate"), CubeMesh, FVector(427.0f, 0.0f, 6.0f),
		FVector(6.0f, 540.0f, 12.0f), FRotator::ZeroRotator, BrassMat, false);

	CreateStaticPart(TEXT("CounterFrontTrimTop"), CubeMesh, FVector(427.0f, 0.0f, 92.0f),
		FVector(6.0f, 540.0f, 4.0f), FRotator::ZeroRotator, BrassMat, false);

	CreateStaticPart(TEXT("CounterSidePanelLeft"), CubeMesh, FVector(480.0f, -282.0f, 51.0f),
		FVector(96.0f, 4.0f, 94.0f), FRotator::ZeroRotator, CounterTopMat, false);

	CreateStaticPart(TEXT("CounterSidePanelRight"), CubeMesh, FVector(480.0f, 282.0f, 51.0f),
		FVector(96.0f, 4.0f, 94.0f), FRotator::ZeroRotator, CounterTopMat, false);

	// Prateleiras e painel de chaves na parede atras do balcao (+X).
	CreateStaticPart(TEXT("ShelfBackPanel"), CubeMesh, FVector(896.0f, 0.0f, 150.0f),
		FVector(8.0f, 520.0f, 300.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("ShelfUprightLeft"), CubeMesh, FVector(880.0f, -245.0f, 150.0f),
		FVector(36.0f, 12.0f, 290.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("ShelfUprightCenter"), CubeMesh, FVector(880.0f, 0.0f, 150.0f),
		FVector(36.0f, 10.0f, 290.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	CreateStaticPart(TEXT("ShelfUprightRight"), CubeMesh, FVector(880.0f, 245.0f, 150.0f),
		FVector(36.0f, 12.0f, 290.0f), FRotator::ZeroRotator, DarkWoodMat, true);

	const float ShelfHeights[] = { 90.0f, 140.0f, 190.0f, 240.0f };
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(ShelfHeights); ++Index)
	{
		const FName ShelfName(*FString::Printf(TEXT("ShelfBoard_%d"), Index));
		CreateStaticPart(ShelfName, CubeMesh, FVector(880.0f, 0.0f, ShelfHeights[Index]),
			FVector(34.0f, 500.0f, 6.0f), FRotator::ZeroRotator, CounterTopMat, true);
	}

	// Pequenos livros de registro e caixas provisorias sobre as prateleiras.
	CreateStaticPart(TEXT("LedgerStackA"), CubeMesh, FVector(878.0f, -180.0f, 153.0f),
		FVector(22.0f, 34.0f, 20.0f), FRotator::ZeroRotator, BookMatA, false);

	CreateStaticPart(TEXT("LedgerStackB"), CubeMesh, FVector(878.0f, -110.0f, 151.0f),
		FVector(20.0f, 24.0f, 16.0f), FRotator::ZeroRotator, BookMatB, false);

	CreateStaticPart(TEXT("KeyBoxAccentLeft"), CubeMesh, FVector(878.0f, -145.0f, 206.0f),
		FVector(16.0f, 80.0f, 26.0f), FRotator::ZeroRotator, BrassMat, false);

	CreateStaticPart(TEXT("LedgerStackC"), CubeMesh, FVector(878.0f, 125.0f, 154.0f),
		FVector(22.0f, 40.0f, 22.0f), FRotator::ZeroRotator, BookMatB, false);

	CreateStaticPart(TEXT("LedgerStackD"), CubeMesh, FVector(878.0f, 185.0f, 203.0f),
		FVector(20.0f, 32.0f, 20.0f), FRotator::ZeroRotator, BookMatA, false);
}

void AHotelReceptionPlaceholder::BuildLighting(
	UStaticMesh* CubeMesh,
	UStaticMesh* CylinderMesh,
	UMaterialInterface* FixtureMat,
	UMaterialInterface* LampGlowMat)
{
	// Luminaria suspensa central.
	CreateStaticPart(TEXT("LampRodCenter"), CubeMesh, FVector(-120.0f, 0.0f, 380.0f),
		FVector(4.0f, 4.0f, 40.0f), FRotator::ZeroRotator, FixtureMat, false);
	CreateStaticPart(TEXT("LampShadeCenter"), CylinderMesh, FVector(-120.0f, 0.0f, 358.0f),
		FVector(46.0f, 46.0f, 10.0f), FRotator::ZeroRotator, LampGlowMat, false);

	CreateWarmPointLight(TEXT("PointLightLobbyCenter"), FVector(-120.0f, 0.0f, 338.0f),
		1800.0f, 1150.0f, FColor(255, 204, 132), true);

	// Luminaria sobre o balcao de recepcao.
	CreateStaticPart(TEXT("LampRodCounter"), CubeMesh, FVector(460.0f, 0.0f, 378.0f),
		FVector(4.0f, 4.0f, 44.0f), FRotator::ZeroRotator, FixtureMat, false);
	CreateStaticPart(TEXT("LampShadeCounter"), CylinderMesh, FVector(460.0f, 0.0f, 354.0f),
		FVector(38.0f, 38.0f, 10.0f), FRotator::ZeroRotator, LampGlowMat, false);

	CreateWarmPointLight(TEXT("PointLightCounterFill"), FVector(480.0f, 0.0f, 326.0f),
		1400.0f, 950.0f, FColor(255, 196, 118), true);

	// Spot focado diretamente sobre o balcao e o bilhete.
	CreateWarmSpotLight(TEXT("SpotLightWelcomeNote"), FVector(452.0f, 0.0f, 340.0f),
		FRotator(-85.0f, 0.0f, 0.0f), 2600.0f, 650.0f, 22.0f, 48.0f, FColor(255, 218, 152));

	// Luz suave proxima a entrada para evitar cantos completamente escuros.
	CreateStaticPart(TEXT("LampBaseEntrance"), CylinderMesh, FVector(-620.0f, 0.0f, 394.0f),
		FVector(30.0f, 30.0f, 8.0f), FRotator::ZeroRotator, LampGlowMat, false);

	CreateWarmPointLight(TEXT("PointLightEntrance"), FVector(-620.0f, 0.0f, 350.0f),
		900.0f, 850.0f, FColor(238, 188, 124), false);
}

void AHotelReceptionPlaceholder::SpawnWelcomeNote()
{
	if (SpawnedNoteActor.IsValid())
	{
		SpawnedNoteActor->EnsureVisualsBuilt();
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogHotelVespera, Error, TEXT("HotelReceptionPlaceholder::SpawnWelcomeNote - World invalido."));
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Posicionado sobre o tampo do balcao (Z = 110.0), ligeiramente rotacionado para leitura natural.
	const FVector NoteLocation(452.0f, 0.0f, 110.0f);
	const FRotator NoteRotation(0.0f, -8.0f, 0.0f);

	AHotelWelcomeNoteActor* NoteActor = World->SpawnActor<AHotelWelcomeNoteActor>(
		AHotelWelcomeNoteActor::StaticClass(),
		NoteLocation,
		NoteRotation,
		SpawnParams);

	if (NoteActor)
	{
		NoteActor->EnsureVisualsBuilt();
		SpawnedNoteActor = NoteActor;
		UE_LOG(LogHotelVespera, Log, TEXT("Bilhete de boas-vindas criado sobre o balcao em (%s)."),
			*NoteLocation.ToCompactString());
	}
	else
	{
		UE_LOG(LogHotelVespera, Error, TEXT("HotelReceptionPlaceholder: falha ao spawnar AHotelWelcomeNoteActor."));
	}
}

UStaticMeshComponent* AHotelReceptionPlaceholder::CreateStaticPart(
	const FName& ComponentName,
	UStaticMesh* Mesh,
	const FVector& Center,
	const FVector& SizeCm,
	const FRotator& Rotation,
	UMaterialInterface* Material,
	bool bEnableCollision)
{
	UStaticMeshComponent* MeshComp = NewObject<UStaticMeshComponent>(this, ComponentName);
	if (!MeshComp)
	{
		return nullptr;
	}

	MeshComp->SetMobility(EComponentMobility::Movable);
	MeshComp->SetupAttachment(SceneRoot);
	MeshComp->SetStaticMesh(Mesh);
	MeshComp->SetRelativeLocation(Center);
	MeshComp->SetRelativeRotation(Rotation);
	MeshComp->SetRelativeScale3D(SizeCm / 100.0f);

	if (Material)
	{
		MeshComp->SetMaterial(0, Material);
	}

	if (bEnableCollision)
	{
		MeshComp->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
		MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	else
	{
		MeshComp->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
		MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	MeshComp->RegisterComponent();
	GeneratedComponents.Add(MeshComp);
	return MeshComp;
}

UPointLightComponent* AHotelReceptionPlaceholder::CreateWarmPointLight(
	const FName& ComponentName,
	const FVector& Location,
	float IntensityLumens,
	float AttenuationRadius,
	const FColor& LightColor,
	bool bCastShadows)
{
	UPointLightComponent* LightComp = NewObject<UPointLightComponent>(this, ComponentName);
	if (!LightComp)
	{
		return nullptr;
	}

	LightComp->SetMobility(EComponentMobility::Movable);
	LightComp->SetupAttachment(SceneRoot);
	LightComp->SetRelativeLocation(Location);
	LightComp->SetIntensityUnits(ELightUnits::Lumens);
	LightComp->SetIntensity(IntensityLumens);
	LightComp->SetAttenuationRadius(AttenuationRadius);
	LightComp->SetLightColor(FLinearColor(LightColor));
	LightComp->SetCastShadows(bCastShadows);
	LightComp->RegisterComponent();

	GeneratedComponents.Add(LightComp);
	return LightComp;
}

USpotLightComponent* AHotelReceptionPlaceholder::CreateWarmSpotLight(
	const FName& ComponentName,
	const FVector& Location,
	const FRotator& Rotation,
	float IntensityLumens,
	float AttenuationRadius,
	float InnerConeAngle,
	float OuterConeAngle,
	const FColor& LightColor)
{
	USpotLightComponent* SpotComp = NewObject<USpotLightComponent>(this, ComponentName);
	if (!SpotComp)
	{
		return nullptr;
	}

	SpotComp->SetMobility(EComponentMobility::Movable);
	SpotComp->SetupAttachment(SceneRoot);
	SpotComp->SetRelativeLocation(Location);
	SpotComp->SetRelativeRotation(Rotation);
	SpotComp->SetIntensityUnits(ELightUnits::Lumens);
	SpotComp->SetIntensity(IntensityLumens);
	SpotComp->SetAttenuationRadius(AttenuationRadius);
	SpotComp->SetInnerConeAngle(InnerConeAngle);
	SpotComp->SetOuterConeAngle(OuterConeAngle);
	SpotComp->SetLightColor(FLinearColor(LightColor));
	SpotComp->SetCastShadows(true);
	SpotComp->RegisterComponent();

	GeneratedComponents.Add(SpotComp);
	return SpotComp;
}

UMaterialInterface* AHotelReceptionPlaceholder::CreateColorMaterial(
	UMaterialInterface* BaseMaterial,
	const FLinearColor& Color)
{
	if (!BaseMaterial)
	{
		return nullptr;
	}

	UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
	if (DynMat)
	{
		DynMat->SetVectorParameterValue(TEXT("Color"), Color);
		return DynMat;
	}

	return BaseMaterial;
}
