#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/HotelInteractable.h"
#include "HotelWelcomeNoteActor.generated.h"

class AHotelPlayerCharacter;
class UBoxComponent;
class UMaterialInterface;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/**
 * Ator interativo do bilhete de boas-vindas deixado sobre o balcao da recepcao.
 * Implementa IHotelInteractable e exibe o texto em pt-BR na tela e no log ao interagir.
 */
UCLASS()
class HOTELVESPERA_API AHotelWelcomeNoteActor : public AActor, public IHotelInteractable
{
	GENERATED_BODY()

public:
	AHotelWelcomeNoteActor();

	virtual void BeginPlay() override;

	/** Constroi a geometria provisoria do bilhete (idempotente). */
	void EnsureVisualsBuilt();

	// IHotelInteractable
	virtual void Interact_Implementation(AHotelPlayerCharacter* Interactor) override;
	virtual FText GetInteractionText_Implementation() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|Note")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotel|Note")
	TObjectPtr<UBoxComponent> InteractionBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Note")
	FText InteractionPrompt;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Note")
	FText NoteMessage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hotel|Note", meta = (ClampMin = "1.0"))
	float MessageDurationSeconds = 8.0f;

private:
	UStaticMeshComponent* AddCubePart(
		const FName& ComponentName,
		UStaticMesh* CubeMesh,
		const FVector& LocalCenter,
		const FVector& SizeCm,
		UMaterialInterface* Material);

	UMaterialInterface* CreateColorMaterial(
		UMaterialInterface* BaseMaterial,
		const FLinearColor& Color) const;

	UPROPERTY(Transient)
	TArray<TObjectPtr<USceneComponent>> GeneratedComponents;

	bool bVisualsBuilt = false;

	static constexpr uint64 NoteMessageKey = 1001ULL;
};
