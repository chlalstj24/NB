#include "NBPlayerState.h"
#include "Net/UnrealNetwork.h"

ANBPlayerState::ANBPlayerState()
{
	CurrentAttempts = 0;
}

void ANBPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ANBPlayerState, CurrentAttempts);
}

void ANBPlayerState::AddAttempt()
{
	if (HasAuthority())
	{
		CurrentAttempts++;
	}
}
