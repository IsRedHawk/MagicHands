// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicHandsSubsystem.h"
#include "Engine/HitResult.h"
#include "MagicCasterComponent.generated.h"

class AMagicSpellActor;
struct FMagicCutData;
class UCameraComponent;
class UUserWidget;

UENUM(BlueprintType)
enum class EMagicCastState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Casting UMETA(DisplayName = "Casting")
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MAGICHANDS_API UMagicCasterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMagicCasterComponent();
	
	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Casting")
	EMagicCastState CurrentState = EMagicCastState::Idle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float CastingTimeDilation = 0.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float CastingTimeout = 10.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float CastingVignetteIntensity = 0.5f;
	
	UPROPERTY(Transient)
	TWeakObjectPtr<UCameraComponent> OwnerCamera;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float AimMaxDistance = 5000.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float RayMinDistance = 200.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float FireMinDistance = 500.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float ThunderMinDistance = 500.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	float CutMinDistance = 200.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	TSubclassOf<AMagicSpellActor> RaySpellClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHand|Casting")
	TSubclassOf<UUserWidget> CrosshairWidgetClass;
	
	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> CrosshairWidget;

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Casting")
	void EnterCasting();

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Casting")
	void ExitCasting();

	UFUNCTION()
	void HandleMagicGesture(FString Gesture, FString Label);

	UFUNCTION()
	void HandleMagicCut(FMagicCutData MagicCutData);
	
	UFUNCTION(BlueprintCallable, Category = "MagicHand|Casting")
	bool ComputeAimPoint(FVector& OutPoint, FHitResult& OutHit) const;
	
	UFUNCTION(BlueprintCallable, Category = "MagicHand|Casting")
	double CalculateDistance(const FVector& VectorA, const FVector& VectorB) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	FTimerHandle MagicHandleTime;
};
