#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NBGameState.generated.h"

UCLASS()
class NB_API ANBGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ANBGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Baseball")
	bool bIsGameOver;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Baseball")
	FString GameStatusMessage;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Baseball")
	int32 RemainingTime;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Baseball")
	class APlayerState* CurrentTurnPlayer;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Baseball")
	int32 CurrentTurnPlayerIndex;
};
