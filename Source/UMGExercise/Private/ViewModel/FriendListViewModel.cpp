#include "ViewModel/FriendListViewModel.h"
#include "Objects/FriendEntryViewObject.h"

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

	InitiliazeFromService();
}

void UFriendListViewModel::ToggleConnectedList()
{
	UE_MVVM_SET_PROPERTY_VALUE(
		bIsConnectedListVisible,
		!bIsConnectedListVisible
	);
}

void UFriendListViewModel::ToggleDisconnectedList()
{
	UE_MVVM_SET_PROPERTY_VALUE(
		bIsDisconnectedListVisible,
		!bIsDisconnectedListVisible
	);
}

void UFriendListViewModel::InitiliazeFromService()
{
	UFriendEntryViewObject* TestEntry = NewObject<UFriendEntryViewObject>(this);

	CachedEntries.Reset();
	ConnectedFriends.Reset();
	DisconnectedFriends.Reset();

	TArray<FFriendData> Friends;
	CacheFriendService->GetAllFriends(Friends);

	for (const FFriendData& Friend : Friends)
	{
		ApplyFriendDiff(Friend);
	}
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

	// Add to the correct list
	if (Friend.bIsConnected)
	{		
		ConnectedFriends.Add(Entry);

		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(
			ConnectedFriends
		);

		UE_MVVM_SET_PROPERTY_VALUE(LastConnectedFriend, Entry);

		// Trigger the event notification
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(OnFriendConnected);
	}
	else
	{
		DisconnectedFriends.Add(Entry);

		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(
			DisconnectedFriends
		);
	}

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
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(
			ConnectedFriends
		);
	}

	if (bRemovedDisconnected)
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(
			DisconnectedFriends
		);
	}
}
