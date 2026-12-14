// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Sockets.h"
#include "Tickable.h"
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MagicHandsSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FMagicCutData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Cut")
	FString Label;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Cut")
	FVector2D StartPoint = FVector2D::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Cut")
	FVector2D EndPoint = FVector2D::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Cut")
	float Length = 0.0f;
};

USTRUCT(BlueprintType)
struct FMagicHandsData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Hands")
	FString Label;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Hands")
	TArray<FVector> Points;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Hands")
	bool bIsVisible = false;

	UPROPERTY(BlueprintReadOnly, Category = "Magic | Hands")
	float LastUpdatedTime = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMagicGesture, FString, GestureName, FString, HandLabel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMagicCut, FMagicCutData, MagicCutData);

UCLASS()
class MAGICHANDS_API UMagicHandsSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override;
	virtual TStatId GetStatId() const override;

	UFUNCTION(BlueprintCallable, Category = "Magic | Hands")
	bool GetHandData(const FString& Label, FMagicHandsData& OutData) const;

	UPROPERTY(BlueprintAssignable, Category = "Magic | Hands")
	FOnMagicGesture OnMagicGesture;

	UPROPERTY(BlueprintAssignable, Category = "Magic | Hands")
	FOnMagicCut OnMagicCut;

private:
	void TryConnect();
	void HandleMessage(const FString& Message);

	FSocket* Socket = nullptr;
	FString MessageBuffer;
	TArray<uint8> ReceivedData;
	float Time;
	float CheckInterval;

	FMagicHandsData LeftMagicHandData;
	FMagicHandsData RightMagicHandData;
	float UpdateInterval = 0.30f;
};
