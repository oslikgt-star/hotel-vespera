#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HotelReceptionPlaceholder.generated.h"

class AHotelWelcomeNoteActor;
class UMaterialInterface;
class UPointLightComponent;
class USceneComponent;
class USpotLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

/**
 * Constroi em C++ uma recepcao provisoria fechada e jogavel (18m x 12m x 4m)
 * usando exclusivamente formas basicas do motor (/Engine/BasicShapes/*).
 */
UCLASS()
class HOTELVESPERA_API AHotelReceptionPlaceholder : public AActor
{
	GENERATED_BODY()

public:
	AHotelReceptionPlaceholder();

	virtual void BeginPlay() override;

	/** Constroi geometria, iluminacao e spawna o bilhete de boas-vindas (idempotente). */
	void EnsureBuilt();

	UFUNCTION(BlueprintPure, Category = "Hotel|World")
	AHotelWelcomeNoteActor* GetWelcomeNoteActor() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|World")
	TObjectPtr<USceneComponent> SceneRoot;

private:
	UStaticMeshComponent* CreateStaticPart(
		const FName& ComponentName,
		UStaticMesh* Mesh,
		const FVector& Center,
		const FVector& SizeCm,
		const FRotator& Rotation,
		UMaterialInterface* Material,
		bool bEnableCollision);

	UPointLightComponent* CreateWarmPointLight(
		const FName& ComponentName,
		const FVector& Location,
		float IntensityLumens,
		float AttenuationRadius,
		const FColor& LightColor,
		bool bCastShadows);

	USpotLightComponent* CreateWarmSpotLight(
		const FName& ComponentName,
		const FVector& Location,
		const FRotator& Rotation,
		float IntensityLumens,
		float AttenuationRadius,
		float InnerConeAngle,
		float OuterConeAngle,
		const FColor& LightColor);

	UMaterialInterface* CreateColorMaterial(
		UMaterialInterface* BaseMaterial,
		const FLinearColor& Color);

	void BuildStructure(
		UStaticMesh* CubeMesh,
		UMaterialInterface* FloorMat,
		UMaterialInterface* WallMat,
		UMaterialInterface* CeilingMat,
		UMaterialInterface* DarkWoodMat);

	void BuildReceptionFurniture(
		UStaticMesh* CubeMesh,
		UMaterialInterface* DarkWoodMat,
		UMaterialInterface* CounterTopMat,
		UMaterialInterface* BrassMat,
		UMaterialInterface* RugMat,
		UMaterialInterface* RugTrimMat,
		UMaterialInterface* BookMatA,
		UMaterialInterface* BookMatB);

	void BuildLighting(
		UStaticMesh* CubeMesh,
		UStaticMesh* CylinderMesh,
		UMaterialInterface* FixtureMat,
		UMaterialInterface* LampGlowMat);

	void SpawnWelcomeNote();

	UPROPERTY(Transient)
	TArray<TObjectPtr<USceneComponent>> GeneratedComponents;

	UPROPERTY(Transient)
	TWeakObjectPtr<AHotelWelcomeNoteActor> SpawnedNoteActor;

	bool bIsBuilt = false;

	// Dimensoes internas da sala em centimetros (18m x 12m x 4m).
	static constexpr float RoomHalfLengthX = 900.0f;
	static constexpr float RoomHalfWidthY = 600.0f;
	static constexpr float RoomHeightZ = 400.0f;
	static constexpr float WallThickness = 40.0f;
};
