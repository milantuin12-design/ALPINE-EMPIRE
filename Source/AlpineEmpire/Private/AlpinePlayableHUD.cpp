#include "AlpinePlayableHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"

void AAlpinePlayableHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas) return;

    UFont* Font = GEngine ? GEngine->GetLargeFont() : nullptr;
    if (!Font) return;

    const float X = 42.0f;
    float Y = 36.0f;
    const FLinearColor White(0.94f, 0.97f, 1.0f, 1.0f);
    const FLinearColor Cyan(0.32f, 0.82f, 1.0f, 1.0f);
    DrawText(TEXT("ALPINE EMPIRE"), Cyan, X, Y, Font, 1.15f); Y += 42.0f;
    DrawText(TEXT("FREE SKI  |  MOUNTAIN PLAYTEST"), White, X, Y, Font, 0.72f); Y += 38.0f;
    DrawText(TEXT("W / S  Ski forward / slow down"), White, X, Y, Font, 0.62f); Y += 27.0f;
    DrawText(TEXT("A / D  Turn     SHIFT  Brake"), White, X, Y, Font, 0.62f); Y += 27.0f;
    DrawText(TEXT("Mouse  Look around     SPACE  Jump"), White, X, Y, Font, 0.62f);

    const float BottomY = Canvas->ClipY - 52.0f;
    DrawText(TEXT("EARLY PLAYABLE FOUNDATION - RESORT BUILD MODE IN DEVELOPMENT"), FLinearColor(0.72f,0.82f,0.9f,0.85f),
        42.0f, BottomY, Font, 0.55f);
}