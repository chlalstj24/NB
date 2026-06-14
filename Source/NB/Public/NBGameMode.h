#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBGameMode.generated.h"

UCLASS()
class NB_API ANBGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANBGameMode();
	virtual void BeginPlay() override;
	void ProcessGuess(class ANBPlayerController* PC, const FString& GuessString);
	void SwitchTurn();
	void ResetGame();

private:
	void GenerateSecretNumber();
	FString CalculateScore(const FString& Guess, int32& OutS, int32& OutB);
	void OnTimerTick();
	void FinishGame(FString ResultMessage);

	FTimerHandle GameTimerHandle;
	TArray<int32> SecretNumber;
	bool bIsGameOver;
	
	UPROPERTY(EditAnywhere, Category = "Baseball")
	int32 MaxAttemptsPerPlayer;
};
