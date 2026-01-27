#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Subsystem/FriendService.h"
#include <Types/MVVMEventField.h>

#include "FriendListViewModel.generated.h"

class UFriendEntryViewObject;

UCLASS(BlueprintType)
class UMGEXERCISE_API UFriendListViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void Initialize(UFriendService* FriendService);

	UFUNCTION(BlueprintCallable)
	void ToggleConnectedList();

	UFUNCTION(BlueprintCallable)
	void ToggleDisconnectedList();

	UPROPERTY(FieldNotify, BlueprintReadOnly)
	TArray<UFriendEntryViewObject*> ConnectedFriends;

	UPROPERTY(BlueprintReadOnly, FieldNotify)
	UFriendEntryViewObject* LastConnectedFriend;

	UFUNCTION(BlueprintPure, FieldNotify)
	FMVVMEventField OnFriendConnected() const { return{}; }
private:
	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	bool bIsConnectedListVisible = true;

	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	bool bIsDisconnectedListVisible = true;

	UPROPERTY(FieldNotify, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<UFriendEntryViewObject*> DisconnectedFriends;

	UPROPERTY()
	TWeakObjectPtr<UFriendService> CacheFriendService = nullptr;

	TMap<FGuid, UFriendEntryViewObject*> CachedEntries;

	void InitiliazeFromService();

	void ApplyFriendDiff(const FFriendData& Friend);

	void HandleFriendStatusChanged(const FFriendData& UpdateFriend);

	void RemoveFromLists(const FGuid& Id);
};
