// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MagicHandsPawn.generated.h"

class UMagicCasterComponent;
class USceneComponent;
class UCameraComponent;
class UMagicHandComponent;
class USkeletalMeshComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionInstance;
struct FInputActionValue;

UENUM(BlueprintType)
enum class EMagicHandSocket : uint8
{
	IndexTip UMETA(DisplayName = "Index Tip"),
	PalmTop UMETA(DisplayName = "Palm Top")
};

UCLASS()
class MAGICHANDS_API AMagicHandsPawn : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AMagicHandsPawn();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UFUNCTION(BlueprintCallable, Category = "MagicHands|Magic")
	bool GetHandSocketLocation(const FString& HandLabel, EMagicHandSocket Socket, FVector& OutLocation) const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Components Variables
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> LeftHand;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> RightHand;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UMagicHandComponent> LeftMagicHandComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UMagicHandComponent> RightMagicHandComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UMagicCasterComponent> MagicCasterComponent;

	//Input Variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> JumpAction;
	
	//Sockets Names
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Magic")
	FName RightIndexSocketName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Magic")
	FName LeftIndexSocketName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Magic")
	FName RightPalmSocketName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Magic")
	FName LeftPalmSocketName;

	//Input Functions
	void Move(const FInputActionInstance& Value);
	void Look(const FInputActionValue& Value);
};
