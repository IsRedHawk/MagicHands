// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicHandComponent.generated.h"

USTRUCT(BlueprintType)
struct FFingerCalibrationData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	TArray<int32> Landmarks;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	TArray<float> BonesLengthsSqrd;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	TArray<float> MaxBonesAngles;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	bool bRemapFirstBone = false;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	float FirstBoneAngleOpen = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	float FirstBoneAngleClosed = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	TArray<float> CurlOpen;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	TArray<float> CurlClosed;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	float ThumbDistOpen = 1.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Calibration")
	float ThumbDistClosed = 0.45f;
};

USTRUCT(BlueprintType)
struct FFingerCurlData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Curl")
	float Curl1 = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Curl")
	float Curl2 = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Curl")
	float Curl3 = 0.f;
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MAGICHANDS_API UMagicHandComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMagicHandComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//Finger Rotation
	UPROPERTY(EditAnywhere, Category = "MagicHand|Calibration")
	TArray<FFingerCalibrationData> FingerCalibrationData;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Curl")
	TArray<FFingerCurlData> CurrentCurls;

	//Hand Position
	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	void SetHandLabel(FString NewLabel);

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	FString GetHandLabel() const;

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	void SetHandVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	bool IsHandVisible() const;

	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Position")
	FVector CurrentHandLocation = FVector::ZeroVector;

	//Hand Rotation
	UPROPERTY(BlueprintReadOnly, Category = "MagicHand|Rotation")
	FQuat CurrentHandRotation = FQuat::Identity;

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	void SetFlipPalmNormal(bool bFlipNormal);

	UFUNCTION(BlueprintCallable, Category = "MagicHand|Position")
	bool IsFlipPalmNormal() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	//Finger Rotation
	FVector PointConvert(const FVector& PixelPoint, const FVector& WristPixel, const FVector& Forward, const FVector& Side, const FVector& SideNormal, double K) const;
	double BoneCurl(const FVector& SegA, const FVector& SegB, float MaxAngle) const;
	double BoneAngle(const FVector& SegA, const FVector& SegB) const;

	UPROPERTY(Transient)
	TArray<FFingerCurlData> TargetCurls;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Curl")
	float InterpSpeed = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Curl")
	float DeadZoneDegrees = 10.f;

	//Hand Position
	UPROPERTY(Transient)
	FVector TargetHandLocation = FVector::ZeroVector;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	FString HandLabel = "right";

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	bool bHandVisible = false;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float HorizontalMin = -140.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float HorizontalMax = 140.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float VerticalTop = 53.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float VerticalBottom = -52.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float HandDistance = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Position")
	float HandInterpSpeed = 10.f;	

	//Hand Rotation
	FVector WebcamToCameraSpace(const FVector& WebcamPoint) const;

	UPROPERTY(Transient)
	FQuat TargetHandRotation = FQuat::Identity;
	
	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Rotation")
	float HandRotationInterpSpeed = 10.f;

	UPROPERTY(EditDefaultsOnly, Category = "MagicHand|Rotation")
	bool bFlipPalmNormal = false;
};
