// Fill out your copyright notice in the Description page of Project Settings.

#include "MagicHandAnimInstance.h"
#include "GameFramework/Pawn.h"

void UMagicHandAnimInstance::FillRotators(FFingerRotators& Out, const FFingerCurlData& Curl) const
{
	Out.Bone1 = FRotator(0.f, 0.f, Curl.Curl1);
	Out.Bone2 = FRotator(0.f, 0.f, Curl.Curl2);
	Out.Bone3 = FRotator(0.f, 0.f, Curl.Curl3);
}

void UMagicHandAnimInstance::FindHandComponent()
{
	APawn* Pawn = TryGetPawnOwner();
	if (!Pawn)
	{
		return;
	}

	TArray<UMagicHandComponent*> Components;
	Pawn->GetComponents<UMagicHandComponent>(Components);

	for (UMagicHandComponent* Component : Components)
	{
		if (Component && Component->GetHandLabel() == Label)
		{
			MagicHandComponent = Component;
			return;
		}
	}
}

void UMagicHandAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	FindHandComponent();
}

void UMagicHandAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!MagicHandComponent.IsValid())
	{
		FindHandComponent();

		if (!MagicHandComponent.IsValid())
		{
			return;
		}
	}

	const TArray<FFingerCurlData>& Curls = MagicHandComponent->CurrentCurls;

	if (Curls.IsValidIndex(0)) 
	{ 
		FillRotators(IndexRotators, Curls[0]); 
	}
	
	if (Curls.IsValidIndex(1)) 
	{ 
		FillRotators(MiddleRotators, Curls[1]); 
	}

	if (Curls.IsValidIndex(2)) 
	{ 
		FillRotators(RingRotators, Curls[2]); 
	}

	if (Curls.IsValidIndex(3)) 
	{ 
		FillRotators(PinkyRotators, Curls[3]); 
	}

	if (Curls.IsValidIndex(4)) 
	{
		FillRotators(ThumbRotators, Curls[4]);
	}
}