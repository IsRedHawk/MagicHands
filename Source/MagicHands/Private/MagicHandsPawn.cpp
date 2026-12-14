// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicHandsPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "MagicHandComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "MagicCasterComponent.h"

AMagicHandsPawn::AMagicHandsPawn()
{
 	PrimaryActorTick.bCanEverTick = false;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->bUsePawnControlRotation = true;

	LeftHand = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("LeftHand"));
	LeftHand->SetupAttachment(CameraComponent);

	RightHand = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("RightHand"));
	RightHand->SetupAttachment(CameraComponent);

	LeftMagicHandComponent = CreateDefaultSubobject<UMagicHandComponent>(TEXT("LeftMagicHandComp"));
	LeftMagicHandComponent->SetHandLabel("left");
	LeftMagicHandComponent->SetFlipPalmNormal(true);

	RightMagicHandComponent = CreateDefaultSubobject<UMagicHandComponent>(TEXT("RightMagicHandComp"));
	RightMagicHandComponent->SetHandLabel("right");
	
	MagicCasterComponent = CreateDefaultSubobject<UMagicCasterComponent>(TEXT("MagicCasterComp"));

}

// Called when the game starts or when spawned
void AMagicHandsPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMagicHandsPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMagicHandsPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	UEnhancedInputLocalPlayerSubsystem* PlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

	PlayerSubsystem->ClearAllMappings();
	PlayerSubsystem->AddMappingContext(InputMappingContext, 0);

	UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	InputComp->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMagicHandsPawn::Move);
	InputComp->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMagicHandsPawn::Look);
	InputComp->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	InputComp->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
}

void AMagicHandsPawn::Move(const FInputActionInstance& Value)
{
	FRotator Rotator = GetControlRotation();
	Rotator.Pitch = 0.f;
	Rotator.Roll = 0.f;

	FVector2D Movement = Value.GetValue().Get<FVector2D>();

	AddMovementInput(Rotator.Vector(), Movement.Y);

	FVector RightVector = FRotationMatrix(Rotator).GetScaledAxis(EAxis::Y);
	AddMovementInput(RightVector, Movement.X);
}

void AMagicHandsPawn::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisValue = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxisValue.X);
	AddControllerPitchInput(LookAxisValue.Y);
}

bool AMagicHandsPawn::GetHandSocketLocation(const FString& HandLabel, EMagicHandSocket Socket, FVector& OutLocation) const
{
	const bool bRight = (HandLabel == TEXT("right"));
	const bool bLeft = (HandLabel == TEXT("left"));
	if (!bRight && !bLeft)
	{
		return false;
	}

	USkeletalMeshComponent* HandMesh = bRight ? RightHand.Get() : LeftHand.Get();
	if (!HandMesh)
	{
		return false;
	}

	FName SocketName;
	switch (Socket)
	{
	case EMagicHandSocket::IndexTip:
		SocketName = bRight ? RightIndexSocketName : LeftIndexSocketName;
		break;
	case EMagicHandSocket::PalmTop:
		SocketName = bRight ? RightPalmSocketName : LeftPalmSocketName;
		break;
	default:
		return false;
	}

	if (!HandMesh->DoesSocketExist(SocketName))
	{
		return false;
	}

	OutLocation = HandMesh->GetSocketLocation(SocketName);
	return true;
}