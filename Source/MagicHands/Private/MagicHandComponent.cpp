// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicHandComponent.h"
#include "MagicHandsSubsystem.h"
#include "Engine/GameInstance.h"

UMagicHandComponent::UMagicHandComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMagicHandComponent::BeginPlay()
{
	Super::BeginPlay();

	TargetCurls.SetNum(FingerCalibrationData.Num());
	CurrentCurls.SetNum(FingerCalibrationData.Num());	
}

void UMagicHandComponent::SetHandLabel(FString NewLabel) 
{
	HandLabel = NewLabel;
}

FString UMagicHandComponent::GetHandLabel() const
{
	return HandLabel;
}

void UMagicHandComponent::SetHandVisible(bool bVisible)
{
	bHandVisible = bVisible;
}

bool UMagicHandComponent::IsHandVisible() const
{
	return bHandVisible;
}

void UMagicHandComponent::SetFlipPalmNormal(bool bFlipNormal)
{
	bFlipPalmNormal = bFlipNormal;
}

bool UMagicHandComponent::IsFlipPalmNormal() const
{
	return bFlipPalmNormal;
}

FVector UMagicHandComponent::PointConvert(const FVector& PixelPoint, const FVector& WristPixel, const FVector& Forward, const FVector& Side, const FVector& SideNormal, double K) const
{
	const FVector Delta = PixelPoint - WristPixel;

	const double X = -FVector::DotProduct(Delta, SideNormal) * K;
	const double Y = -FVector::DotProduct(Delta, Forward) * K;
	const double Z = FVector::DotProduct(Delta, Side) * K;

	return FVector(X, Y, Z);
}

double UMagicHandComponent::BoneCurl(const FVector& SegA, const FVector& SegB, float MaxAngle) const
{
	const double AngleDeg = BoneAngle(SegA, SegB);
	const double Angle = FMath::Clamp(AngleDeg - DeadZoneDegrees, 0.0, static_cast<double>(MaxAngle));

	return -Angle;
}

double UMagicHandComponent::BoneAngle(const FVector& SegA, const FVector& SegB) const
{
	const double Dot = FMath::Clamp(FVector::DotProduct(SegA, SegB), -1.0, 1.0);
	double AngleDeg = FMath::RadiansToDegrees(FMath::Acos(Dot));

	return AngleDeg;
}

FVector UMagicHandComponent::WebcamToCameraSpace(const FVector& WebcamPoint) const
{
	FVector NewVector;
	NewVector.X = -WebcamPoint.Z;
	NewVector.Y = WebcamPoint.X;
	NewVector.Z = -WebcamPoint.Y;

	return NewVector;
}

void UMagicHandComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UWorld* World = GetWorld();
	if (!World) 
	{
		bHandVisible = false;
		return;
	}

	UGameInstance* GameInstance = World->GetGameInstance();
	if (!GameInstance)
	{
		bHandVisible = false;
		return;
	}

	UMagicHandsSubsystem* Subsystem = GameInstance->GetSubsystem<UMagicHandsSubsystem>();
	if (!Subsystem)
	{
		bHandVisible = false;
		return;
	}

	FMagicHandsData HandData;
	if (!Subsystem->GetHandData(HandLabel, HandData))
	{
		bHandVisible = false;
		return;
	}

	if (!HandData.bIsVisible || HandData.Points.Num() < 21)
	{
		bHandVisible = false;
		return;
	}

	const TArray<FVector>& P = HandData.Points;

	const double HandSize = (P[5] - P[0]).Size();
	if (HandSize < KINDA_SMALL_NUMBER) 
	{
		bHandVisible = false;
		return;
	}
	
	const FVector Wrist = P[0];
	TargetHandLocation.Y = FMath::GetMappedRangeValueClamped(FVector2D(0, 1), FVector2D(HorizontalMin, HorizontalMax), Wrist.X);
	TargetHandLocation.Z = FMath::GetMappedRangeValueClamped(FVector2D(0, 1), FVector2D(VerticalTop, VerticalBottom), Wrist.Y);
	TargetHandLocation.X = HandDistance;

	bHandVisible = true;

	const FVector Forward = (P[9] - P[0]).GetSafeNormal();
	const FVector Side = (P[5] - P[17]).GetSafeNormal();
	const FVector SideNormal = FVector::CrossProduct(Forward, Side).GetSafeNormal();
	const FVector SideCorrected = FVector::CrossProduct(SideNormal, Forward).GetSafeNormal();
	const double K = 9.74 / HandSize;

	const FVector NewForward = WebcamToCameraSpace(Forward).GetSafeNormal();
	const FVector NewSideNormal = WebcamToCameraSpace(SideNormal).GetSafeNormal();
	FRotator HandRotation;
	if (bFlipPalmNormal)
	{
		HandRotation = FRotationMatrix::MakeFromYZ(NewForward, NewSideNormal).Rotator();
	}
	else
	{
		HandRotation = FRotationMatrix::MakeFromYZ(NewForward, -NewSideNormal).Rotator();
	}
	TargetHandRotation = FQuat(HandRotation);

	for (int32 FingerIndex = 0; FingerIndex < FingerCalibrationData.Num(); ++FingerIndex)
	{
		const FFingerCalibrationData& Calibration = FingerCalibrationData[FingerIndex];

		if (Calibration.Landmarks.Num() < 4 || Calibration.BonesLengthsSqrd.Num() < 3 || Calibration.MaxBonesAngles.Num() < 3 || (Calibration.bRemapFirstBone && (Calibration.CurlOpen.Num() < 3 || Calibration.CurlClosed.Num() < 3)))
		{
			continue;
		}

		FVector Converted[4];
		bool bValid = true;

		for (int32 i = 0; i < 4; ++i)
		{
			const int32 LandmarkIndex = Calibration.Landmarks[i];
			if (!P.IsValidIndex(LandmarkIndex))
			{
				bValid = false;
				break;
			}
			Converted[i] = PointConvert(P[LandmarkIndex], P[0], Forward, SideCorrected, SideNormal, K);
		}

		if (!bValid)
		{
			continue;
		}

		Converted[0].Z = 0.0;
		for (int32 i = 1; i < 4; ++i)
		{
			const double dX = Converted[i].X - Converted[i - 1].X;
			const double dY = Converted[i].Y - Converted[i - 1].Y;

			const double Depth = FMath::Sqrt(FMath::Max(0.0, Calibration.BonesLengthsSqrd[i - 1] - (dX * dX + dY * dY)));

			Converted[i].Z = Converted[i - 1].Z + Depth;
		}

		const FVector Seg0(0.0, -1.0, 0.0);
		const FVector Seg1 = (Converted[1] - Converted[0]).GetSafeNormal();
		const FVector Seg2 = (Converted[2] - Converted[1]).GetSafeNormal();
		const FVector Seg3 = (Converted[3] - Converted[2]).GetSafeNormal();

		if (Calibration.bRemapFirstBone)
		{
			const double DistThumbMiddle = FVector::Dist(P[4], P[9]) / HandSize;
			const double Closure = FMath::GetMappedRangeValueClamped(FVector2D(Calibration.ThumbDistOpen, Calibration.ThumbDistClosed), FVector2D(0.0, 1.0), DistThumbMiddle);

			TargetCurls[FingerIndex].Curl1 = FMath::Lerp(Calibration.CurlOpen[0], Calibration.CurlClosed[0], Closure);
			TargetCurls[FingerIndex].Curl2 = FMath::Lerp(Calibration.CurlOpen[1], Calibration.CurlClosed[1], Closure);
			TargetCurls[FingerIndex].Curl3 = FMath::Lerp(Calibration.CurlOpen[2], Calibration.CurlClosed[2], Closure);
		}
		else
		{
			TargetCurls[FingerIndex].Curl1 = BoneCurl(Seg0, Seg1, Calibration.MaxBonesAngles[0]);
			TargetCurls[FingerIndex].Curl2 = BoneCurl(Seg1, Seg2, Calibration.MaxBonesAngles[1]);
			TargetCurls[FingerIndex].Curl3 = BoneCurl(Seg2, Seg3, Calibration.MaxBonesAngles[2]);
		}
	}

	const int32 CurlCount = FMath::Min(CurrentCurls.Num(), TargetCurls.Num());

	for (int32 i = 0; i < CurlCount; ++i)
	{
		CurrentCurls[i].Curl1 = FMath::FInterpTo(CurrentCurls[i].Curl1, TargetCurls[i].Curl1, DeltaTime, InterpSpeed);
		CurrentCurls[i].Curl2 = FMath::FInterpTo(CurrentCurls[i].Curl2, TargetCurls[i].Curl2, DeltaTime, InterpSpeed);
		CurrentCurls[i].Curl3 = FMath::FInterpTo(CurrentCurls[i].Curl3, TargetCurls[i].Curl3, DeltaTime, InterpSpeed);
	}

	CurrentHandLocation = FMath::VInterpTo(CurrentHandLocation, TargetHandLocation, DeltaTime, HandInterpSpeed);
	CurrentHandRotation = FMath::QInterpTo(CurrentHandRotation, TargetHandRotation, DeltaTime, HandRotationInterpSpeed);
}

