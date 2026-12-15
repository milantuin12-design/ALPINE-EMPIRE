#include "AlpineEmpireGameMode.h"
#include "AlpinePlayableCharacter.h"
#include "AlpinePlayableHUD.h"
#include "AlpineMountainTerrainActor.h"
#include "AlpineForestScatterActor.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AAlpineEmpireGameMode::AAlpineEmpireGameMode()
{
    DefaultPawnClass = AAlpinePlayableCharacter::StaticClass();
    HUDClass = AAlpinePlayableHUD::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

void AAlpineEmpireGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildPlayableMountainWorld();
}

void AAlpineEmpireGameMode::BuildPlayableMountainWorld()
{
    if (!GetWorld()) return;

    AAlpineMountainTerrainActor* Terrain = GetWorld()->SpawnActorDeferred<AAlpineMountainTerrainActor>(
        AAlpineMountainTerrainActor::StaticClass(), FTransform::Identity);
    if (!Terrain) return;
    Terrain->ChunksPerSide = 8;
    Terrain->CellsPerChunk = 12;
    Terrain->ChunkSizeMeters = 900.0f;
    Terrain->BaseElevationMeters = 850.0f;
    Terrain->MountainReliefMeters = 1650.0f;
    Terrain->RidgeSharpness = 0.78f;
    Terrain->bGenerateCollision = true;
    Terrain->FinishSpawning(FTransform::Identity);

    const float StartHeightCm = Terrain->GetElevationAtLocalXY(0.0f, 0.0f) * 100.0f;
    const FVector StartLocation(0.0f, 0.0f, StartHeightCm + 260.0f);
    GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), StartLocation, FRotator(0.0f, 180.0f, 0.0f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMeshFinder(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (ConeMeshFinder.Succeeded())
    {
        AAlpineForestScatterActor* Forest = GetWorld()->SpawnActor<AAlpineForestScatterActor>(
            AAlpineForestScatterActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        if (Forest)
        {
            Forest->Terrain = Terrain;
            Forest->TreeMesh = ConeMeshFinder.Object;
            Forest->AverageTreeSpacingMeters = 145.0f;
            Forest->TreeDensity = 0.44f;
            Forest->MinimumTreeElevationMeters = 900.0f;
            Forest->MaximumTreeElevationMeters = 2050.0f;
            Forest->GenerateForest();
        }
    }

    ADirectionalLight* Sun = GetWorld()->SpawnActor<ADirectionalLight>(
        ADirectionalLight::StaticClass(), FVector(0.0f, 0.0f, 500000.0f), FRotator(-42.0f, -32.0f, 0.0f));
    if (Sun && Sun->GetLightComponent())
    {
        Sun->GetLightComponent()->SetIntensity(8.0f);
        Sun->GetLightComponent()->SetLightColor(FLinearColor(0.88f, 0.93f, 1.0f));
    }
}