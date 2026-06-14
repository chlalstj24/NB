#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NBChatWidget.generated.h"

UCLASS()
class NB_API UNBChatWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Baseball")
	void OnReceiveMessage(const FString& Message);
};
