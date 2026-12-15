#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AlpinePlayableCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

/** First playable skiing character. Uses CharacterMovement for collision and slope response. */
UCLASS()
class ALPINEEMPIRE_API AAlpinePlayableCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAlpinePlayableCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category="Skiing")
    float SkiAcceleration = 1.0f;

    UPROPERTY(EditAnywhere, Category="Skiing")
    float MaximumSkiSpeed = 4200.0f;

    UPROPERTY(EditAnywhere, Category="Skiing")
    float BrakeStrength = 0.82f;

    float ForwardInput = 0.0f;
    float TurnInput = 0.0f;
    bool bBraking = false;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void SetBrake(bool bPressed);
    void ClearBrake();
    void ApplySkiPhysics(float DeltaSeconds);
};