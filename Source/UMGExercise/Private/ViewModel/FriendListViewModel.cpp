#include "ViewModel/FriendListViewModel.h"
#include <Types/DataTypes.h>
#include <Subsystem/FriendService.h>

void UFriendListViewModel::SetConnectedFriends(TArray<FFriendEntryViewData> NewList) 
{
	UE_MVVM_SET_PROPERTY_VALUE(ConnectedFriends, NewList);
}

void UFriendListViewModel::SetDisconnectedFriends(TArray<FFriendEntryViewData> NewList)
{
	UE_MVVM_SET_PROPERTY_VALUE(DisconnectedFriends, NewList);
}

void UFriendListViewModel::SetbIsConnectedListVisible(bool bVisible)
{
	UE_MVVM_SET_PROPERTY_VALUE(bIsConnectedListVisible, bVisible);
}

void UFriendListViewModel::ToggleConnectedList()
{
	SetbIsConnectedListVisible(!bIsConnectedListVisible);
}

void UFriendListViewModel::RefreshFriendList() 
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UGameInstance* GI = World->GetGameInstance();
	if (!GI) 
	{
		return;
	}

	UFriendService* FriendService = GI->GetSubsystem<UFriendService>();
	if (!FriendService) 
	{
		return;
	}

	TArray<FFriendEntryViewData> NewConnected;
	TArray<FFriendEntryViewData> NewDisconnected;

	const TMap<FString, FFriendData>& RawMap = FriendService->GetFriendMap();

	for (auto& It : RawMap) {
		const FFriendData& RawFriend = It.Value;

		FFriendEntryViewData Entry;
		Entry.Nickname = It.Key;
		Entry.Level = RawFriend.Level;
		Entry.bIsConnected = RawFriend.bIsConnected;

		if (Entry.bIsConnected) 
		{
			NewConnected.Add(Entry);
		}
		else
		{
			NewDisconnected.Add(Entry);
		}
	}

	SetConnectedFriends(NewConnected);
	SetDisconnectedFriends(NewDisconnected);
}

