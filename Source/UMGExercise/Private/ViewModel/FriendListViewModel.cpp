#include "ViewModel/FriendListViewModel.h"

void UFriendListViewModel::Initialize(UFriendService* FriendService)
{
	CacheFriendService = FriendService;
	if (!CacheFriendService.IsValid())
	{
		return;
	}

	CacheFriendService->OnFriendStatusChanged.AddUObject(
		this,
		&UFriendListViewModel::HandleFriendStatusChanged
	);

	UE_LOG(LogTemp, Error, TEXT("FriendListViewModel Initialize CALLED"));

	InitiliazeFromService();
}

void UFriendListViewModel::ToggleConnectedList()
{
	UE_MVVM_SET_PROPERTY_VALUE(
		bIsConnectedListVisible,
		!bIsConnectedListVisible
	);

	UE_LOG(LogTemp, Warning, TEXT("bIsConnectedListVisible %s"), bIsConnectedListVisible ? *FString("true") : *FString("false"));
}

void UFriendListViewModel::InitiliazeFromService()
{
	UE_LOG(LogTemp, Error,
		TEXT("VM instance: %s"),
		*GetNameSafe(this)
	);

	UE_LOG(LogTemp, Error, TEXT("FriendListViewModel InitiliazeFromService CALLED"));

	UFriendEntryViewObject* TestEntry =
		NewObject<UFriendEntryViewObject>(this);

	TestEntry->Id = FGuid::NewGuid();
	TestEntry->Nickname = TEXT("TEST FRIEND");
	TestEntry->Level = 99;

	ConnectedFriends.Add(TestEntry);

	UE_MVVM_SET_PROPERTY_VALUE(
		ConnectedFriends,
		ConnectedFriends
	);

	//CachedEntries.Reset();
	//ConnectedFriends.Reset();
	//DisconnectedFriends.Reset();

	//TArray<FFriendData> Friends;
	//CacheFriendService->GetAllFriends(Friends);



	//for (const FFriendData& Friend : Friends)
	//{
	//	ApplyFriendDiff(Friend);
	//}
}

void UFriendListViewModel::ApplyFriendDiff(const FFriendData& Friend)
{
	const FGuid& Id = Friend.Id;

	RemoveFromLists(Id);

	//Build / update cached entry
	UFriendEntryViewObject*& Entry = CachedEntries.FindOrAdd(Id);

	if (!Entry)
	{
		Entry = NewObject<UFriendEntryViewObject>(this);
	}

	Entry->Id = Friend.Id;
	Entry->Nickname = Friend.Nickname;
	Entry->Level = Friend.Level;

	UE_LOG(LogTemp, Warning, TEXT("UFriendEntryViewObject"));
	
	// Add to the correct list
	if (Friend.bIsConnected)
	{
		ConnectedFriends.Add(Entry);
		UE_MVVM_SET_PROPERTY_VALUE(
			ConnectedFriends,
			ConnectedFriends
		);
	}
	else
	{
		DisconnectedFriends.Add(Entry);
		UE_MVVM_SET_PROPERTY_VALUE(
			DisconnectedFriends,
			DisconnectedFriends
		);
	}

	UE_LOG(LogTemp, Warning,
		TEXT("ApplyFriendDiff: %s -> %s | Connected=%d Disconnected=%d"),
		*Friend.Nickname,
		Friend.bIsConnected ? TEXT("Connected") : TEXT("Disconnected"),
		ConnectedFriends.Num(),
		DisconnectedFriends.Num()
	);
}


void UFriendListViewModel::HandleFriendStatusChanged(const FFriendData& UpdateFriend)
{
	ApplyFriendDiff(UpdateFriend);
}

void UFriendListViewModel::RemoveFromLists(const FGuid& Id)
{
	auto Predicate = [&Id, this](UObject* Obj)
		{
			const UFriendEntryViewObject* Entry =
				Cast<UFriendEntryViewObject>(Obj);

			return Entry && Entry->Id == Id;
		};
	const bool bRemovedConnected = ConnectedFriends.RemoveAll(Predicate) > 0;
	const bool bRemovedDisconnected = DisconnectedFriends.RemoveAll(Predicate) > 0;

	if (bRemovedConnected)
	{
		UE_MVVM_SET_PROPERTY_VALUE(
			ConnectedFriends,
			ConnectedFriends
		);
	}

	if (bRemovedDisconnected)
	{
		UE_MVVM_SET_PROPERTY_VALUE(
			DisconnectedFriends,
			DisconnectedFriends
		);
	}
}
