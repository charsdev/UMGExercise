// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Types/DataTypes.h"
#include "Engine/DataTable.h"
#include "FriendService.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFriendStatusChange, const FFriendData&, UpdateFriend);

UCLASS(Abstract, Blueprintable)
class UMGEXERCISE_API UFriendService : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UPROPERTY(BlueprintAssignable, Category = "FriendService | Events")
	FOnFriendStatusChange OnFriendStatusChanged;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	TObjectPtr<UDataTable> FriendsDataTable;

	TMap<FString, FFriendData> GetFriendMap() const;

private:
	UPROPERTY()
	TMap<FString, FFriendData> FriendsMap;

	FTimerHandle SimulationTimerHandle;

	void SimulateStatusChange();
};
