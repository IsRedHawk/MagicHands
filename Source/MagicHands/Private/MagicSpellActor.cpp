// Fill out your copyright notice in the Description page of Project Settings.

#include "MagicSpellActor.h"

#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Field/FieldSystemComponent.h"


AMagicSpellActor::AMagicSpellActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;
	
	NiagaraComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComp"));
	NiagaraComp->SetupAttachment(SceneRoot);
	NiagaraComp->SetAutoActivate(false);
	
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComp"));
	AudioComponent->SetupAttachment(SceneRoot);
	AudioComponent->SetAutoActivate(false);
	
	FieldSystemComp = CreateDefaultSubobject<UFieldSystemComponent>(TEXT("FieldSystemComp"));
	FieldSystemComp->SetupAttachment(SceneRoot);
}

void AMagicSpellActor::InitSpell(const FVector& Start, const FVector& End, const FHitResult& Hit)
{
	StartPoint = Start;
	EndPoint = End;
	AimHit = Hit;
	
	SetActorLocation(Start);
	SetActorRotation((End - Start).Rotation());

	NiagaraComp->Activate(true);
	AudioComponent->Play();

	SetLifeSpan(SpellDuration);
	OnSpellInitialized();
}