// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "MagicHandComponent.h"
#include "MagicHandAnimInstance.generated.h"

USTRUCT(BlueprintType)
struct FFingerRotators
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FRotator Bone1 = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FRotator Bone2 = FRotator::ZeroRotator;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FRotator Bone3 = FRotator::ZeroRotator;
};

UCLASS()
class MAGICHANDS_API UMagicHandAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FFingerRotators ThumbRotators;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FFingerRotators IndexRotators;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FFingerRotators MiddleRotators;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FFingerRotators RingRotators;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotators")
	FFingerRotators PinkyRotators;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Rotators")
	FString Label = "right";

private:
	void FillRotators(FFingerRotators& Out, const FFingerCurlData& Curl) const;
	void FindHandComponent();

	TWeakObjectPtr<UMagicHandComponent> MagicHandComponent;
};
