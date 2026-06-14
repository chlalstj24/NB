#include "NBGameMode.h"
#include "NBPlayerController.h"
#include "NBPlayerState.h"
#include "NBGameState.h"
#include "TimerManager.h"
#include "GameFramework/PlayerState.h"

ANBGameMode::ANBGameMode()
{
	bIsGameOver = false;
	MaxAttemptsPerPlayer = 3;
}

void ANBGameMode::BeginPlay()
{
	Super::BeginPlay();
	GenerateSecretNumber();
	GetWorldTimerManager().SetTimer(GameTimerHandle, this, &ANBGameMode::OnTimerTick, 1.0f, true, 2.0f);
}

void ANBGameMode::OnTimerTick()
{
	if (bIsGameOver) return;

	ANBGameState* GS = GetGameState<ANBGameState>();
	if (GS && GS->PlayerArray.Num() > 0)
	{
		if (GS->CurrentTurnPlayer == nullptr)
		{
			GS->CurrentTurnPlayer = GS->PlayerArray[0];
			GS->CurrentTurnPlayerIndex = 0;
			GS->RemainingTime = 30;
		}

		GS->RemainingTime--;

		if (GS->RemainingTime < 0)
		{
			for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
			{
				if (ANBPlayerController* PC = Cast<ANBPlayerController>(It->Get()))
					PC->Client_ReceiveMessage(TEXT("[시스템] 시간 초과! 턴이 넘어갑니다."));
			}
			SwitchTurn();
		}
	}
}

void ANBGameMode::GenerateSecretNumber()
{
	SecretNumber.Empty();
	TArray<int32> Pool;
	for (int32 i = 1; i <= 9; ++i) Pool.Add(i);
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Pool.Num() - 1);
		SecretNumber.Add(Pool[Index]);
		Pool.RemoveAt(Index);
	}
	UE_LOG(LogTemp, Warning, TEXT("정답: %d %d %d"), SecretNumber[0], SecretNumber[1], SecretNumber[2]);
}

void ANBGameMode::ProcessGuess(ANBPlayerController* PC, const FString& GuessString)
{
	if (bIsGameOver || !PC) return;

	ANBPlayerState* PS = PC->GetPlayerState<ANBPlayerState>();
	if (!PS) return;

	if (GuessString.Len() != 3 || !GuessString.IsNumeric())
	{
		PC->Client_ReceiveMessage(TEXT("[시스템] 3자리 숫자를 입력하세요."));
		return;
	}

	TSet<TCHAR> UniqueChars;
	for (TCHAR C : GuessString)
	{
		if (C == '0')
		{
			PC->Client_ReceiveMessage(TEXT("[시스템] 1~9 사이의 숫자만 입력 가능합니다."));
			return;
		}
		UniqueChars.Add(C);
	}

	if (UniqueChars.Num() != 3)
	{
		PC->Client_ReceiveMessage(TEXT("[시스템] 중복되지 않은 숫자를 입력하세요."));
		return;
	}

	int32 S = 0, B = 0;
	FString Result = CalculateScore(GuessString, S, B);
	PS->AddAttempt();

	FString Msg = FString::Printf(TEXT("[%s] %s -> %s (%d/%d)"), *PS->GetPlayerName(), *GuessString, *Result, PS->CurrentAttempts, MaxAttemptsPerPlayer);
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ANBPlayerController* TargetPC = Cast<ANBPlayerController>(It->Get()))
			TargetPC->Client_ReceiveMessage(Msg);
	}

	if (S == 3)
	{
		FinishGame(FString::Printf(TEXT("승자 : %s!"), *PS->GetPlayerName()));
		return;
	}

	bool bAnyPlayerCanContinue = false;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ANBPlayerState* OtherPS = It->Get()->GetPlayerState<ANBPlayerState>())
		{
			if (OtherPS->CurrentAttempts < MaxAttemptsPerPlayer)
			{
				bAnyPlayerCanContinue = true;
				break;
			}
		}
	}

	if (!bAnyPlayerCanContinue)
	{
		FinishGame(FString::Printf(TEXT("무승부! 정답: %d%d%d"), SecretNumber[0], SecretNumber[1], SecretNumber[2]));
	}
	else
	{
		SwitchTurn();
	}
}

void ANBGameMode::SwitchTurn()
{
	if (bIsGameOver) return;

	ANBGameState* GS = GetGameState<ANBGameState>();
	if (GS && GS->PlayerArray.Num() > 0)
	{
		int32 CurrentIndex = GS->PlayerArray.Find(GS->CurrentTurnPlayer);
		int32 NextIndex = (CurrentIndex + 1) % GS->PlayerArray.Num();
		GS->CurrentTurnPlayer = GS->PlayerArray[NextIndex];
		GS->CurrentTurnPlayerIndex = NextIndex;
		GS->RemainingTime = 30;
	}
}

void ANBGameMode::FinishGame(FString ResultMessage)
{
	bIsGameOver = true;
	ANBGameState* GS = GetGameState<ANBGameState>();
	if (GS)
	{
		GS->bIsGameOver = true;
		GS->GameStatusMessage = ResultMessage;
	}

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ANBPlayerController* TargetPC = Cast<ANBPlayerController>(It->Get()))
			TargetPC->Client_ShowResult(ResultMessage);
	}

	GetWorldTimerManager().ClearTimer(GameTimerHandle);
	GetWorldTimerManager().SetTimer(GameTimerHandle, this, &ANBGameMode::ResetGame, 5.0f, false);
}

void ANBGameMode::ResetGame()
{
	GetWorld()->ServerTravel(GetWorld()->GetOutermost()->GetName());
}

FString ANBGameMode::CalculateScore(const FString& Guess, int32& OutS, int32& OutB)
{
	OutS = 0; OutB = 0;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Digit = Guess[i] - '0';
		if (Digit == SecretNumber[i]) OutS++;
		else if (SecretNumber.Contains(Digit)) OutB++;
	}
	return (OutS == 0 && OutB == 0) ? TEXT("OUT") : FString::Printf(TEXT("%dS %dB"), OutS, OutB);
}
