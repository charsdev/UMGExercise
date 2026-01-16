#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "FriendEntryViewObject.generated.h"

UCLASS(BlueprintType)
class UFriendEntryViewObject : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	FGuid Id;

	UPROPERTY(BlueprintReadOnly)
	FString Nickname;

	UPROPERTY(BlueprintReadOnly)
	int32 Level = 1;
};
