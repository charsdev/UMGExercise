#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "FriendListViewModel.generated.h"

USTRUCT(BlueprintType)
struct FFriendEntryViewData 
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString Nickname;

	UPROPERTY(BlueprintReadOnly)
	int32 Level = 1;

	UPROPERTY(BlueprintReadOnly)
	bool bIsConnected = false;

	// Workaround to made works UE_MVVM_SET_PROPERTY_VALUE
	bool operator==(const FFriendEntryViewData& Other) const 
	{
		return Nickname == Other.Nickname && Level == Other.Level && bIsConnected == Other.bIsConnected;
	}
};

UCLASS(BlueprintType)
class UMGEXERCISE_API UFriendListViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Category = "FieldNotify")
	TArray<FFriendEntryViewData> ConnectedFriends;

	void SetConnectedFriends(TArray<FFriendEntryViewData> NewList);

	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Category = "FieldNotify")
	TArray<FFriendEntryViewData> DisconnectedFriends;

	void SetDisconnectedFriends(TArray<FFriendEntryViewData> NewList);

	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Category = "FieldNotify")
	bool bIsConnectedListVisible = true;

	void SetbIsConnectedListVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	void ToggleConnectedList();

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	void RefreshFriendList();
};
