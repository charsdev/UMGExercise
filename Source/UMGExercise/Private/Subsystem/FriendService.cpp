#include "Subsystem/FriendService.h"
#include "Engine/World.h"

void UFriendService::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UDataTable* Table = FriendsDataTable.LoadSynchronous();
	if (!Table)
	{
		UE_LOG(LogTemp, Error,TEXT("FriendServiceSubsystem: Failed to load DataTable"));
		return;
	}

	const TMap<FName, uint8*>& RowMap = FriendsDataTable->GetRowMap();

	for (const TPair<FName, uint8*>& Pair : RowMap)
	{
		FFriendData* RowData = reinterpret_cast<FFriendData*>(Pair.Value);

		if (RowData)
		{
			FriendsById.Add(RowData->Id, *RowData);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(
		SimulationTimerHandle,
		this,
		&UFriendService::SimulateRandomStatusChange,
		FMath::FRandRange(2.f, 4.f),
		true
	);
}

void UFriendService::GetAllFriends(TArray<FFriendData>& OutFriends) const
{
	OutFriends.Reset();
	OutFriends.Reserve(FriendsById.Num());

	for (const TPair<FGuid, FFriendData>& Pair : FriendsById)
	{
		OutFriends.Add(Pair.Value);
	}
}

const FFriendData* UFriendService::FindFriendById(const FGuid& Id) const
{
	return FriendsById.Find(Id);
}

void UFriendService::SetFriendConnectionState(
	const FGuid& Id,
	bool bConnected
)
{
	FFriendData* Friend = FriendsById.Find(Id);
	if (!Friend || Friend->bIsConnected == bConnected)
	{
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("SetFriendConnectionState"));

	Friend->bIsConnected = bConnected;
	OnFriendStatusChanged.Broadcast(*Friend);
}

void UFriendService::SimulateRandomStatusChange()
{
	if (FriendsById.IsEmpty()) return;

	UE_LOG(LogTemp, Warning, TEXT("SimulateRandomStatusChange"));

	const int32 RandomIndex = FMath::RandRange(0, FriendsById.Num() - 1);

	auto It = FriendsById.CreateIterator();
	for (int32 i = 0; i < RandomIndex; ++i)
	{
		++It;
	}

	FFriendData& Friend = It.Value();
	SetFriendConnectionState(Friend.Id, !Friend.bIsConnected);
}