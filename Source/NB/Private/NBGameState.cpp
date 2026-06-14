#include "NBGameState.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerState.h"

ANBGameState::ANBGameState()
{
	bIsGameOver = false;
	GameStatusMessage = TEXT("대기 중...");
	RemainingTime = 30;
	CurrentTurnPlayer = nullptr;
	CurrentTurnPlayerIndex = 0;
}

void ANBGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ANBGameState, bIsGameOver);
	DOREPLIFETIME(ANBGameState, GameStatusMessage);
	DOREPLIFETIME(ANBGameState, RemainingTime);
	DOREPLIFETIME(ANBGameState, CurrentTurnPlayer);
	DOREPLIFETIME(ANBGameState, CurrentTurnPlayerIndex);
}
