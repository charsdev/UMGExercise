#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "FriendEntryViewObject.generated.h"

UCLASS(BlueprintType)
class UFriendEntryViewObject : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UPROPERTY(FieldNotify, BlueprintReadOnly)
	FGuid Id;

	UPROPERTY(FieldNotify, BlueprintReadOnly, Setter)
	FString Nickname;

	UPROPERTY(FieldNotify, BlueprintReadOnly)
	int32 Level = 1;

	void SetNickname(const FString& NewNickname)
	{
		UE_MVVM_SET_PROPERTY_VALUE(
			Nickname,
			NewNickname
		);
	}
};
