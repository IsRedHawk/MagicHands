// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/HitResult.h"
#include "MagicSpellActor.generated.h"

class USceneComponent;
class UNiagaraComponent;
class UAudioComponent;
class UFieldSystemComponent;

UCLASS()
class MAGICHANDS_API AMagicSpellActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMagicSpellActor();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MagicHands|Magic")
	TObjectPtr<USceneComponent> SceneRoot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MagicHands|Magic")
	TObjectPtr<UNiagaraComponent> NiagaraComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MagicHands|Magic")
	TObjectPtr<UAudioComponent> AudioComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MagicHands|Magic")
	TObjectPtr<UFieldSystemComponent> FieldSystemComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "MagicHands|Magic")
	float SpellDuration = 5.f;
	
	UPROPERTY(BlueprintReadOnly, Category = "MagicHands|Magic")
	FVector StartPoint = FVector::ZeroVector;
	
	UPROPERTY(BlueprintReadOnly, Category = "MagicHands|Magic")
	FVector EndPoint = FVector::ZeroVector;
	
	UPROPERTY(BlueprintReadOnly, Category = "MagicHands|Spell")
	FHitResult AimHit;
	
	UFUNCTION(BlueprintCallable, Category = "MagicHands|Spell")
	void InitSpell(const FVector& Start, const FVector& End, const FHitResult& Hit);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "MagicHands|Magic")
	void OnSpellInitialized();
	
};
