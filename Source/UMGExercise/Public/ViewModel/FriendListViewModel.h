#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Subsystem/FriendService.h"
#include "Objects/FriendEntryViewObject.h"
#include "FriendListViewModel.generated.h"

UCLASS(BlueprintType)
class UMGEXERCISE_API UFriendListViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void Initialize(UFriendService* FriendService);

	UFUNCTION(BlueprintCallable)
	void ToggleConnectedList();

private:

	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<UObject*> ConnectedFriends;

	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<UObject*> DisconnectedFriends;

	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	bool bIsConnectedListVisible = true;

	UPROPERTY()
	TWeakObjectPtr<UFriendService> CacheFriendService = nullptr;

	TMap<FGuid, UFriendEntryViewObject*> CachedEntries;

	void InitiliazeFromService();

	void ApplyFriendDiff(const FFriendData& Friend);

	void HandleFriendStatusChanged(const FFriendData& UpdateFriend);

	void RemoveFromLists(const FGuid& Id);
};
