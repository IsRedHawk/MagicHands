// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicHandsSubsystem.h"
#include "SocketSubsystem.h"
#include "IPAddress.h"
#include "Interfaces/IPv4/IPv4Address.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Dom/JsonObject.h"

void UMagicHandsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	Time = 0;
	CheckInterval = 5.0f;

	TryConnect();
}

void UMagicHandsSubsystem::Deinitialize()
{
	Super::Deinitialize();

	UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem deinitialized"));
	if (Socket != nullptr)
	{
		Socket->Close();
		ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
		SocketSubsystem->DestroySocket(Socket);
		Socket = nullptr;
		if (Socket == nullptr)
		{
			UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem socket destroyed"));
		}
	}
}

void UMagicHandsSubsystem::TryConnect()
{
	if (Socket == nullptr)
	{
		UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem initialized"));

		ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
		Socket = SocketSubsystem->CreateSocket(NAME_Stream, TEXT("MagicHandsSocket"), false);

		TSharedPtr<FInternetAddr> address = SocketSubsystem->CreateInternetAddr();
		address->SetIp(FIPv4Address(127, 0, 0, 1).Value);
		address->SetPort(5005);

		bool is_connected = Socket->Connect(*address);

		if (!is_connected)
		{
			UE_LOG(LogTemp, Error, TEXT("Socket - MagicHandsSubsystem failed to connect"));
			Socket->Close();
			SocketSubsystem->DestroySocket(Socket);
			Socket = nullptr;
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem connected"));
		}
	}
}

void UMagicHandsSubsystem::HandleMessage(const FString& Message)
{
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> ReaderFactory = TJsonReaderFactory<>::Create(Message);
	if (FJsonSerializer::Deserialize(ReaderFactory, JsonObject) && JsonObject.IsValid())
	{
		FString TypeMessage;
		if (JsonObject->TryGetStringField(TEXT("type"), TypeMessage))
		{
			if (TypeMessage == TEXT("hand"))
			{
				FString Label;
				bool bPointsValid = true;

				const TArray<TSharedPtr<FJsonValue>>* PointsArray = nullptr;
				FMagicHandsData MagicHandsData;
				if(JsonObject->TryGetArrayField(TEXT("point_list"), PointsArray) && JsonObject->TryGetStringField(TEXT("label"), Label) && PointsArray != nullptr && PointsArray->Num() == 21)
				{
					for (const TSharedPtr<FJsonValue>& PointValue : *PointsArray)
					{
						const TArray<TSharedPtr<FJsonValue>>* PointCoords = nullptr;
						if (PointValue->TryGetArray(PointCoords) && PointCoords->Num() >= 3)
						{
							FVector Point;
							Point.X = (*PointCoords)[0]->AsNumber();
							Point.Y = (*PointCoords)[1]->AsNumber();
							Point.Z = (*PointCoords)[2]->AsNumber();
							MagicHandsData.Points.Add(Point);
						}
						else
						{
							bPointsValid = false;
							UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Hand Data - Invalid points received"));
							break;
						}
						
					}
					
					MagicHandsData.Label = Label;
					if (bPointsValid)
					{
						if(MagicHandsData.Label == TEXT("left"))
						{
							LeftMagicHandData = MagicHandsData;
							LeftMagicHandData.bIsVisible = true;
							LeftMagicHandData.LastUpdatedTime = 0.f;
						}
						else if(MagicHandsData.Label == TEXT("right"))
						{
							RightMagicHandData = MagicHandsData;
							RightMagicHandData.bIsVisible = true;
							RightMagicHandData.LastUpdatedTime = 0.f;
						}

						if(MagicHandsData.Label == TEXT("right") || MagicHandsData.Label == TEXT("left"))
						{
							//UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem Hand Data - Label: %s | Points Count: %d"), *MagicHandsData.Label, MagicHandsData.Points.Num());
						}
						else
						{
							UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Hand Data - Invalid label received"));
						}
					}
					else
					{
						UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Hand Data - Invalid points data received"));
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Hand Data - Invalid label or points array received"));
				}
			}
			else if (TypeMessage == TEXT("magic"))
			{
				FString MagicType;
				FString Label;
				bool bDataValid = true;
				FMagicCutData MagicCutData;
				if (JsonObject->TryGetStringField(TEXT("gesture"), MagicType) && JsonObject->TryGetStringField(TEXT("label"), Label))
				{
					const TArray<TSharedPtr<FJsonValue>>* MagicData = nullptr;
					if (MagicType == TEXT("cut"))
					{
						
						if (JsonObject->TryGetArrayField(TEXT("data"), MagicData) && MagicData != nullptr && MagicData->Num() >= 3)
						{
							const TArray<TSharedPtr<FJsonValue>>* Coords = nullptr;
							if ((*MagicData)[0]->TryGetArray(Coords) && Coords->Num() >= 2)
							{
								MagicCutData.StartPoint.X = (*Coords)[0]->AsNumber();
								MagicCutData.StartPoint.Y = (*Coords)[1]->AsNumber();
							}
							else
							{
								bDataValid = false;
							}

							if ((*MagicData)[1]->TryGetArray(Coords) && Coords->Num() >= 2)
							{
								MagicCutData.EndPoint.X = (*Coords)[0]->AsNumber();
								MagicCutData.EndPoint.Y = (*Coords)[1]->AsNumber();
							}
							else
							{
								bDataValid = false;
							}

							double RawLength = 0.0;
							if ((*MagicData)[2]->TryGetNumber(RawLength))
							{
								MagicCutData.Length = FMath::RoundToFloat(static_cast<float>(RawLength) * 10000.0f) / 10000.0f;
							}
							else
							{
								bDataValid = false;
							}

							MagicCutData.Label = Label;
							if (bDataValid)
							{
								if (MagicCutData.Label == TEXT("right") || MagicCutData.Label == TEXT("left"))
								{
									OnMagicCut.Broadcast(MagicCutData);
									UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem Magic Cut - Label: %s | Start: %s | End: %s | Length: %f"), *MagicCutData.Label, *MagicCutData.StartPoint.ToString(), *MagicCutData.EndPoint.ToString(), MagicCutData.Length);
								}
								else
								{
									UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Magic Cut - Invalid label received"));
								}
							}
							else
							{
								UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Magic Cut - Invalid data received"));
							}
						}
						else
						{
							UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Magic Cut - Invalid data array received"));
						}
					}
					else
					{
						if (Label == TEXT("right") || Label == TEXT("left"))
						{
							OnMagicGesture.Broadcast(MagicType, Label);
							UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem Magic Gesture - Gesture: %s | Label: %s"), *MagicType, *Label);
						}
						else
						{
							UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem Magic - Invalid label received"));
						}
					}
				}
			}
		}
	}
}

bool UMagicHandsSubsystem::GetHandData(const FString& Label, FMagicHandsData& OutData) const
{
	if (Label == TEXT("left") && LeftMagicHandData.bIsVisible)
	{
		OutData = LeftMagicHandData;
		return true;
	}
	
	if (Label == TEXT("right") && RightMagicHandData.bIsVisible)
	{
		OutData = RightMagicHandData;
		return true;
	}
	return false;
}

void UMagicHandsSubsystem::Tick(float DeltaTime)
{
	Time += DeltaTime;
	LeftMagicHandData.LastUpdatedTime += DeltaTime;
	RightMagicHandData.LastUpdatedTime += DeltaTime;

	if(LeftMagicHandData.bIsVisible && LeftMagicHandData.LastUpdatedTime > UpdateInterval)
	{
		LeftMagicHandData.bIsVisible = false;
		UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem Left Hand Data - Visibility timeout - Delta: %f | Last Update: %f"), DeltaTime, LeftMagicHandData.LastUpdatedTime);
	}
	
	if(RightMagicHandData.bIsVisible && RightMagicHandData.LastUpdatedTime > UpdateInterval)
	{
		RightMagicHandData.bIsVisible = false;
		UE_LOG(LogTemp, Log, TEXT("Socket - MagicHandsSubsystem Right Hand Data - Visibility timeout - Delta: %f | Last Update: %f"), DeltaTime, RightMagicHandData.LastUpdatedTime);
	}

	if (Socket == nullptr && Time >= CheckInterval)
	{
		TryConnect();
		Time -= CheckInterval;
	}
	else if (Socket != nullptr)
	{
		uint32 PendingDataSize = 0;
		bool HasData = Socket->HasPendingData(PendingDataSize);

		if (HasData)
		{
			ReceivedData.SetNumUninitialized(PendingDataSize + 1);
			int32 BytesRead = 0;
			bool bReadSuccess = Socket->Recv(ReceivedData.GetData(), PendingDataSize, BytesRead);
			if (bReadSuccess && BytesRead > 0)
			{
				ReceivedData[BytesRead] = '\0';
				MessageBuffer += FString(UTF8_TO_TCHAR(reinterpret_cast<const char*>(ReceivedData.GetData())));
				FString SingleMessage;
				while (MessageBuffer.Split(TEXT("\n"), &SingleMessage, &MessageBuffer))
				{
					SingleMessage.TrimEndInline();
					HandleMessage(SingleMessage);
				}
			}
			else if (!bReadSuccess)
			{
				UE_LOG(LogTemp, Error, TEXT("Socket - MagicHandsSubsystem failed to read data"));
				Socket->Close();
				ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
				SocketSubsystem->DestroySocket(Socket);
				Socket = nullptr;
				MessageBuffer.Empty();
			}
		}
		else if (Socket->GetConnectionState() != SCS_Connected || (Socket->Wait(ESocketWaitConditions::WaitForRead, FTimespan::Zero()) && !Socket->HasPendingData(PendingDataSize)))
		{
			UE_LOG(LogTemp, Warning, TEXT("Socket - MagicHandsSubsystem connection lost"));
			Socket->Close();
			ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
			SocketSubsystem->DestroySocket(Socket);
			Socket = nullptr;
			MessageBuffer.Empty();
			Time = 0;
			LeftMagicHandData.bIsVisible = false;
			RightMagicHandData.bIsVisible = false;
		}
	}
}

bool UMagicHandsSubsystem::IsTickable() const
{
	return !IsTemplate();
}

TStatId UMagicHandsSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UMagicHandsSubsystem, STATGROUP_Tickables);
}