#include "Subsystem/FriendService.h"
#include "Engine/World.h"

void UFriendService::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const TMap<FName, uint8*>& RowMap = FriendsDataTable->GetRowMap();

	for (const TPair<FName, uint8*>& Pair : RowMap)
	{
		const FString Nickname = Pair.Key.ToString();
		const FFriendData* RowData = reinterpret_cast<const FFriendData*>(Pair.Value);

		if (RowData)
		{
			FriendsMap.Add(Nickname, *RowData);
		}
	}

	SimulateStatusChange();
}

inline TMap<FString, FFriendData> UFriendService::GetFriendMap() const {
	return FriendsMap;
}

void UFriendService::SimulateStatusChange()
{
	if (FriendsMap.Num() == 0) return;

	TArray<FString> Keys;
	FriendsMap.GetKeys(Keys);

	int32 RandomIndex = FMath::RandRange(0, Keys.Num() - 1);
	FString TargetNickName = Keys[RandomIndex];

	if (FFriendData* FriendToUpdate = FriendsMap.Find(TargetNickName)) {
		FriendToUpdate->bIsConnected = !FriendToUpdate->bIsConnected;
		OnFriendStatusChanged.Broadcast(*FriendToUpdate);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TargetNickName + " is " + (FriendToUpdate->bIsConnected ? "connected" : "disconnected"));
		}
	}

	float NextEventTime = FMath::FRandRange(2.f, 4.f);

	GetWorld()->GetTimerManager().SetTimer(
		SimulationTimerHandle,
		this,
		&UFriendService::SimulateStatusChange,
		NextEventTime,
		false
	);
}