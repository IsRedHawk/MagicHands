// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicCasterComponent.h"
#include "MagicHandsSubsystem.h"
#include "Camera/CameraComponent.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "MagicHandsPawn.h"
#include "MagicSpellActor.h"
#include "Blueprint/UserWidget.h"

// Sets default values for this component's properties
UMagicCasterComponent::UMagicCasterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}


// Called when the game starts
void UMagicCasterComponent::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandleMagicGesture Actual State: %s"), *UEnum::GetValueAsString(CurrentState));
	
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UGameInstance* GameInstance = World->GetGameInstance();
	if (!GameInstance)
	{
		return;
	}

	UMagicHandsSubsystem* MagicHandsSubsystem = GameInstance->GetSubsystem<UMagicHandsSubsystem>();
	if (!MagicHandsSubsystem)
	{
		return;
	}
	
	OwnerCamera = GetOwner()->FindComponentByClass<UCameraComponent>();
	if(!OwnerCamera.IsValid())
	{
		return;
	}
		
	MagicHandsSubsystem->OnMagicGesture.AddDynamic(this, &UMagicCasterComponent::HandleMagicGesture);
	MagicHandsSubsystem->OnMagicCut.AddDynamic(this, &UMagicCasterComponent::HandleMagicCut);
	
	
	OwnerCamera->PostProcessSettings.bOverride_VignetteIntensity = true;
	OwnerCamera->PostProcessSettings.VignetteIntensity = CastingVignetteIntensity;
	OwnerCamera->PostProcessBlendWeight = 0.f;
	
}

void UMagicCasterComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UGameInstance* GameInstance = World->GetGameInstance();
	if (!GameInstance)
	{
		return;
	}

	UMagicHandsSubsystem* MagicHandsSubsystem = GameInstance->GetSubsystem<UMagicHandsSubsystem>();
	if (!MagicHandsSubsystem)
	{
		return;
	}

	MagicHandsSubsystem->OnMagicGesture.RemoveDynamic(this, &UMagicCasterComponent::HandleMagicGesture);
	MagicHandsSubsystem->OnMagicCut.RemoveDynamic(this, &UMagicCasterComponent::HandleMagicCut);

	ExitCasting();
}

void UMagicCasterComponent::HandleMagicGesture(FString Gesture, FString Label)
{
	UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandleMagicGesture Actual State: %s"), *UEnum::GetValueAsString(CurrentState));
	if (CurrentState == EMagicCastState::Idle)
	{
		if (Gesture == "point")
		{
			UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - Point! Actual State: %s"), *UEnum::GetValueAsString(CurrentState));
			EnterCasting();
		}
	}
	else
	{
		FVector AimPoint = FVector::ZeroVector;
		FHitResult AimHit;
		const bool bHit = ComputeAimPoint(AimPoint, AimHit);
		
		if (Gesture == "ray")
		{
			AMagicHandsPawn* HandsPawn = Cast<AMagicHandsPawn>(GetOwner());
			FVector StartPoint;

			if (HandsPawn && RaySpellClass)
			{
				if (HandsPawn->GetHandSocketLocation(Label, EMagicHandSocket::IndexTip, StartPoint))
				{
					if (CalculateDistance(HandsPawn->GetActorLocation(), AimPoint) >= RayMinDistance)
					{
						ExitCasting();

						AMagicSpellActor* Spell = GetWorld()->SpawnActor<AMagicSpellActor>(RaySpellClass, StartPoint, FRotator::ZeroRotator);
						if (Spell)
						{
							Spell->InitSpell(StartPoint, AimPoint, AimHit);
						}
						else
						{
							UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandsPawn and RaySpellClass not found!"));
							ExitCasting();
						}
					}
					else
					{
						UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandsPawn and RaySpellClass not found!"));
						ExitCasting();
					}
				}
				else
				{
					UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandsPawn and RaySpellClass not found!"));
					ExitCasting();
				}
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandsPawn and RaySpellClass not found!"));
				ExitCasting();
			}
		}
	}
}

void UMagicCasterComponent::HandleMagicCut(FMagicCutData MagicCutData)
{
	UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - HandleMagicCut Actual State: %s"), *UEnum::GetValueAsString(CurrentState));
	if (CurrentState == EMagicCastState::Casting)
	{
		UE_LOG(LogTemp, Log, TEXT("Magic: %f"), MagicCutData.Length);
		ExitCasting();
	}
}

bool UMagicCasterComponent::ComputeAimPoint(FVector& OutPoint, FHitResult& OutHit) const
{
	OutHit = FHitResult();

	if (!OwnerCamera.IsValid())
	{
		return false;
	}

	const FVector StartPoint = OwnerCamera->GetComponentLocation();
	const FVector Direction = OwnerCamera->GetForwardVector();
	const FVector EndPoint = StartPoint + (Direction * AimMaxDistance);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(OwnerCamera->GetOwner());

	if (GetWorld()->LineTraceSingleByChannel(OutHit, StartPoint, EndPoint, ECC_Visibility, Params))
	{
		OutPoint = OutHit.ImpactPoint;
		return true;
	}

	OutPoint = EndPoint;
	return false;
}

double UMagicCasterComponent::CalculateDistance(const FVector& VectorA, const FVector& VectorB) const
{
	return FVector::Dist(VectorA, VectorB);
}

void UMagicCasterComponent::EnterCasting()
{
	if (!OwnerCamera.IsValid())
	{
		return;
	}
	
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (!PlayerController)
	{
		return;
	}
	
	CurrentState = EMagicCastState::Casting;
	
	UGameplayStatics::SetGlobalTimeDilation(this, CastingTimeDilation);
	
	AActor* PlayerActor = GetOwner();
	if (!PlayerActor)
	{
		return;
	}
	
	OwnerCamera->PostProcessBlendWeight = 1.f;
	if (CrosshairWidgetClass)
	{
		CrosshairWidget = CreateWidget<UUserWidget>(PlayerController, CrosshairWidgetClass);
		if (CrosshairWidget)
		{
			CrosshairWidget->AddToViewport();
		}
	}
	PlayerActor->CustomTimeDilation = 1 / CastingTimeDilation;
	GetWorld()->GetTimerManager().SetTimer(MagicHandleTime, this, &UMagicCasterComponent::ExitCasting, CastingTimeout * CastingTimeDilation, false);
	UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - EnterCasting"));
}

void UMagicCasterComponent::ExitCasting()
{
	CurrentState = EMagicCastState::Idle;
	
	AActor* PlayerActor = GetOwner();
	if (!PlayerActor)
	{
		return;
	}
	
	UGameplayStatics::SetGlobalTimeDilation(this, 1);
	PlayerActor->CustomTimeDilation = 1;
	GetWorld()->GetTimerManager().ClearTimer(MagicHandleTime);
	
	if (CrosshairWidget && CrosshairWidget->IsInViewport())
	{
		CrosshairWidget->RemoveFromParent();
		CrosshairWidget = nullptr;
	}
	
	if(!OwnerCamera.IsValid())
	{
		return;
	}
	
	OwnerCamera->PostProcessBlendWeight = 0.f;	
	UE_LOG(LogTemp, Log, TEXT("MagicHands Casting - ExitCasting"));
}