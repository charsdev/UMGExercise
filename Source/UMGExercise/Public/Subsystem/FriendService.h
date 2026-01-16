// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/DataTable.h"
#include "FriendService.generated.h"

USTRUCT(BlueprintType)
struct FFriendData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend")
	FGuid Id;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend")
	FString Nickname;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend")
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Friend")
	bool bIsConnected = false;
};

UCLASS(Abstract, Blueprintable)
class UMGEXERCISE_API UFriendService : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	void GetAllFriends(TArray<FFriendData>& OutFriends) const;

	const FFriendData* FindFriendById(const FGuid& Id) const;

	void SetFriendConnectionState(const FGuid& Id, bool bConnected);

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnFriendStatusChanged, const FFriendData&);
	FOnFriendStatusChanged OnFriendStatusChanged;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	TSoftObjectPtr<UDataTable> FriendsDataTable;

private:
	UPROPERTY()
	TMap<FGuid, FFriendData> FriendsById;

	FTimerHandle SimulationTimerHandle;

	void SimulateRandomStatusChange();
};
