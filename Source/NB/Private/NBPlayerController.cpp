#include "NBPlayerController.h"
#include "NBGameMode.h"
#include "NBGameState.h"
#include "GameFramework/PlayerState.h"

bool ANBPlayerController::Server_SubmitGuess_Validate(const FString& GuessString) { return true; }

void ANBPlayerController::Server_SubmitGuess_Implementation(const FString& GuessString)
{
	ANBGameMode* GM = GetWorld()->GetAuthGameMode<ANBGameMode>();
	ANBGameState* GS = GetWorld()->GetGameState<ANBGameState>();

	if (GM && GS && PlayerState)
	{
		if (GS->CurrentTurnPlayer == PlayerState)
		{
			GM->ProcessGuess(this, GuessString);
		}
		else
		{
			Client_ReceiveMessage(TEXT("[시스템] 아직 당신의 턴이 아닙니다!"));
		}
	}
}

bool ANBPlayerController::IsMyTurn() const
{
	ANBGameState* GS = GetWorld()->GetGameState<ANBGameState>();
	if (GS && GS->CurrentTurnPlayer && PlayerState)
	{
		return GS->CurrentTurnPlayer == PlayerState;
	}
	return false;
}

void ANBPlayerController::Client_ReceiveMessage_Implementation(const FString& Message)
{
	OnMessageReceived(Message);
}

void ANBPlayerController::Client_ShowResult_Implementation(const FString& ResultText)
{
	OnShowResult(ResultText);
}
