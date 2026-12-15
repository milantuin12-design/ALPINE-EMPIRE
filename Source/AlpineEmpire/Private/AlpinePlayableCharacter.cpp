#include "AlpinePlayableCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Controller.h"
#include "Engine/Engine.h"

AAlpinePlayableCharacter::AAlpinePlayableCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 92.0f);
    GetCharacterMovement()->GravityScale = 1.0f;
    GetCharacterMovement()->MaxWalkSpeed = MaximumSkiSpeed;
    GetCharacterMovement()->MaxAcceleration = 6200.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 700.0f;
    GetCharacterMovement()->GroundFriction = 0.35f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 420.0f, 0.0f);
    bUseControllerRotationYaw = false;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("SkiCameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 720.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));
    CameraBoom->SetRelativeRotation(FRotator(-19.0f, 0.0f, 0.0f));
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.0f;
    CameraBoom->bEnableCameraRotationLag = true;
    CameraBoom->CameraRotationLagSpeed = 7.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AAlpinePlayableCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = MaximumSkiSpeed;
}

void AAlpinePlayableCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ApplySkiPhysics(DeltaSeconds);
}

void AAlpinePlayableCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AAlpinePlayableCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AAlpinePlayableCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AAlpinePlayableCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AAlpinePlayableCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Brake"), IE_Pressed, this, &AAlpinePlayableCharacter::SetBrake, true);
    PlayerInputComponent->BindAction(TEXT("Brake"), IE_Released, this, &AAlpinePlayableCharacter::ClearBrake);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
}

void AAlpinePlayableCharacter::MoveForward(float Value) { ForwardInput = Value; }
void AAlpinePlayableCharacter::MoveRight(float Value) { TurnInput = Value; }

void AAlpinePlayableCharacter::TurnCamera(float Value)
{
    AddControllerYawInput(Value);
}

void AAlpinePlayableCharacter::LookCamera(float Value)
{
    AddControllerPitchInput(Value);
}

void AAlpinePlayableCharacter::SetBrake(bool bPressed) { bBraking = bPressed; }
void AAlpinePlayableCharacter::ClearBrake() { bBraking = false; }

void AAlpinePlayableCharacter::ApplySkiPhysics(float DeltaSeconds)
{
    if (!Controller) return;

    const FRotator ControlRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    const FVector Forward = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);
    const FVector Right = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::Y);

    if (ForwardInput > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(Forward, ForwardInput * SkiAcceleration);
    }
    else if (ForwardInput < -KINDA_SMALL_NUMBER)
    {
        AddMovementInput(Forward, ForwardInput * 0.45f);
    }

    if (FMath::Abs(TurnInput) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(Right, TurnInput * 0.72f);
    }

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->MaxWalkSpeed = bBraking ? MaximumSkiSpeed * 0.28f : MaximumSkiSpeed;
    Movement->GroundFriction = bBraking ? 7.5f : 0.28f;
    Movement->BrakingDecelerationWalking = bBraking ? 9000.0f : 450.0f;
}