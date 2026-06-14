#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NBPlayerController.generated.h"

UCLASS()
class NB_API ANBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(Server, Reliable, WithValidation, BlueprintCallable, Category = "Baseball")
	void Server_SubmitGuess(const FString& GuessString);

	UFUNCTION(Client, Reliable)
	void Client_ReceiveMessage(const FString& Message);

	UFUNCTION(Client, Reliable)
	void Client_ShowResult(const FString& ResultText);

	UFUNCTION(BlueprintImplementableEvent, Category = "Baseball", meta = (DisplayName = "On Message Received"))
	void OnMessageReceived(const FString& Message);

	UFUNCTION(BlueprintImplementableEvent, Category = "Baseball", meta = (DisplayName = "On Show Result"))
	void OnShowResult(const FString& ResultText);

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	bool IsMyTurn() const;
};
