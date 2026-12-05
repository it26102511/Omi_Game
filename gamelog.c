#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct card{
	int rank;
	int suit;

};

char *rankNames[] = {
	"SEVEN","EIGHT","NINE","TEN","JACK","QUEEN","KING","ACE"
};

char *suitNames[] = {
	"CLUBS","DIAMONDS","HEARTS","SPADES"
};


void createDeck(struct card deck[])
{
	int i = 0;

	for (int suit = 0; suit<4; suit++)
	{
		for (int rank = 0; rank<8; rank++)
		{
			deck[i].rank = rank;
			deck[i].suit = suit;

			i++;
		}
	}
}

void shuffleDeck(struct card deck[])
{
	int i,j;
	struct card temp;

	for (i = 31; i>0; i--)
	{
		j = rand() % (i+1);

		temp = deck[i];
		deck[i] = deck[j];
		deck[j] = temp;
	}

}

void displayDeck(struct card deck[])
{
	for (int i = 0; i<32; i++)
	{
		printf("%s of %s\n", rankNames[deck[i].rank], suitNames[deck[i].suit]);
	}
}


void distributeCards(struct card deck[],
                     struct card hands[][8],
                     int starti,
                     int handPosition)
{
    int decki = starti;

    for (int player = 0; player < 4; player++)
    {
        for (int card = 0; card < 4; card++)
        {
            hands[player][handPosition + card] = deck[decki];

            decki++;
        }
    }
}

void displayPlayerHand(struct card hands[][8],
                       int player,
                       int numberOfCards)
{
    for (int i = 0; i < numberOfCards; i++)
    {
        printf("%d. %s of %s\n",
               i + 1,
               rankNames[hands[player][i].rank],
               suitNames[hands[player][i].suit]);
    }
}



int selectTrump()
{
    int choice;

    printf("========== SELECT TRUMP SUIT ==========\n");

    printf("1. Clubs\n");
    printf("2. Diamonds\n");
    printf("3. Hearts\n");
    printf("4. Spades\n");

    printf("Enter your choice (from 1 to 4): \n");
    scanf("%d", &choice);

    while (choice < 1 || choice > 4)
    {
        printf("Invalid choice! Please select between 1 and 4: ");
        scanf("%d", &choice);
    }

    return choice - 1;
}



int hasSuit(struct card hands[][8], int player,
            int played[][8], int suit)
{
    for (int i = 0; i < 8; i++)
    {
        if (played[player][i] == 0 &&
            hands[player][i].suit == suit)
        {
            return 1;
        }
    }

    return 0;
}



int selectHumanCard(struct card hands[][8],
                    int played[][8],
                    int leadSuit)
{
    int choice;
    int mustFollow = 0;

    if (leadSuit != -1)
    {
        mustFollow = hasSuit(hands, 0, played, leadSuit);
    }

    printf("\nChoose a card to play:\n");

    for (int i = 0; i < 8; i++)
    {
        if (played[0][i] == 0)
        {
            printf("%d. %s of %s\n",
                   i + 1,
                   rankNames[hands[0][i].rank],
                   suitNames[hands[0][i].suit]);
        }
    }

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 8 ||
           played[0][choice - 1] == 1 ||
           (mustFollow &&
            hands[0][choice - 1].suit != leadSuit))
    {
        printf("Invalid card selection. Try again: ");
        scanf("%d", &choice);
    }

    return choice - 1;
}



int getValidMoves(struct card hands[][8],
                  int player,
                  int played[][8],
                  int leadSuit,
                  int validMoves[])
{
    int count = 0;
    int mustFollow = 0;

    if (leadSuit != -1)
    {
        mustFollow = hasSuit(hands, player, played, leadSuit);
    }

    for (int i = 0; i < 8; i++)
    {
        if (played[player][i] == 0)
        {
            if (mustFollow == 0 ||
                hands[player][i].suit == leadSuit)
            {
                validMoves[count] = i;
                count++;
            }
        }
    }

    return count;
}



int selectComputerCard(struct card hands[][8],
                       int player,
                       int played[][8],
                       int leadSuit)
{
    int validMoves[8];

    int count = getValidMoves(hands, player,
                              played, leadSuit,
                              validMoves);

    int randomChoice = rand() % count;

    return validMoves[randomChoice];
}



int determineTrickWinner(struct card trickCards[],
                         int players[],
                         int leadSuit,
                         int trumpSuit)
{
    int winningPosition = 0;

    for (int i = 1; i < 4; i++)
    {
        int currentSuit = trickCards[i].suit;
        int winningSuit = trickCards[winningPosition].suit;

        int currentPriority = 0;
        int winningPriority = 0;

        // Check the current card
        if (currentSuit == trumpSuit)
        {
            currentPriority = 2;
        }
        else if (currentSuit == leadSuit)
        {
            currentPriority = 1;
        }

        // Check the currently winning card
        if (winningSuit == trumpSuit)
        {
            winningPriority = 2;
        }
        else if (winningSuit == leadSuit)
        {
            winningPriority = 1;
        }

        // Compare the two cards
        if (currentPriority > winningPriority)
        {
            winningPosition = i;
        }
        else if (currentPriority == winningPriority &&
                 trickCards[i].rank >
                 trickCards[winningPosition].rank)
        {
            winningPosition = i;
        }
    }

    return players[winningPosition];
}



int findCurrentWinner(struct card trickCards[],
                      int players[],
                      int numberOfCards,
                      int leadSuit,
                      int trumpSuit)
{
    int winningPosition = 0;

    for (int i = 1; i < numberOfCards; i++)
    {
        int currentPriority = 0;
        int winningPriority = 0;

        if (trickCards[i].suit == trumpSuit)
            currentPriority = 2;
        else if (trickCards[i].suit == leadSuit)
            currentPriority = 1;

        if (trickCards[winningPosition].suit == trumpSuit)
            winningPriority = 2;
        else if (trickCards[winningPosition].suit == leadSuit)
            winningPriority = 1;

        if (currentPriority > winningPriority)
        {
            winningPosition = i;
        }
        else if (currentPriority == winningPriority &&
                 currentPriority != 0 &&
                 trickCards[i].rank >
                 trickCards[winningPosition].rank)
        {
            winningPosition = i;
        }
    }

    return players[winningPosition];
}



int cardBeats(struct card candidate,
              struct card currentWinner,
              int leadSuit,
              int trumpSuit)
{
    int candidatePriority = 0;
    int winnerPriority = 0;

    if (candidate.suit == trumpSuit)
        candidatePriority = 2;
    else if (candidate.suit == leadSuit)
        candidatePriority = 1;

    if (currentWinner.suit == trumpSuit)
        winnerPriority = 2;
    else if (currentWinner.suit == leadSuit)
        winnerPriority = 1;

    if (candidatePriority > winnerPriority)
        return 1;

    if (candidatePriority == winnerPriority &&
        candidatePriority != 0 &&
        candidate.rank > currentWinner.rank)
        return 1;

    return 0;
}



int partnerStrategy(struct card hands[][8],
                    int player,
                    int played[][8],
                    int leadSuit,
                    int trumpSuit,
                    struct card trickCards[],
                    int trickPlayers[],
                    int cardsPlayed)
{
    int validMoves[8];

    int count = getValidMoves(
        hands, player, played, leadSuit, validMoves
    );

    if (count == 0)
        return -1;

    int bestCard = validMoves[0];

    // Find the lowest available card
    for (int i = 1; i < count; i++)
    {
        int candidate = validMoves[i];

        if (hands[player][candidate].rank <
            hands[player][bestCard].rank)
        {
            bestCard = candidate;
        }
    }

    // If this player is leading the trick,
    // play the lowest valid card.
    if (cardsPlayed == 0)
        return bestCard;

    // Find the current winning player
    int currentWinner = findCurrentWinner(
        trickCards, trickPlayers, cardsPlayed,
        leadSuit, trumpSuit
    );

    // Check whether the current winner is a teammate
    int partner = (player + 2) % 4;

    if (currentWinner == partner)
        return bestCard;

    // Find the position of the current winner's card
    int winnerPosition = 0;

    for (int i = 0; i < cardsPlayed; i++)
    {
        if (trickPlayers[i] == currentWinner)
        {
            winnerPosition = i;
            break;
        }
    }

    struct card winningCard = trickCards[winnerPosition];

    int winningCardChoice = -1;

    // Find the lowest-ranked card that can beat the winner
    for (int i = 0; i < count; i++)
    {
        int candidate = validMoves[i];

        if (cardBeats(hands[player][candidate],
                      winningCard, leadSuit, trumpSuit))
        {
            if (winningCardChoice == -1 ||
                hands[player][candidate].rank <
                hands[player][winningCardChoice].rank)
            {
                winningCardChoice = candidate;
            }
        }
    }

    if (winningCardChoice != -1)
        return winningCardChoice;

    // If unable to win, play the lowest valid card
    return bestCard;
}



int opponentStrategy(
    struct card hands[][8],
    int player,
    int played[][8],
    int leadSuit,
    int trumpSuit,
    struct card trickCards[],
    int trickPlayers[],
    int cardsPlayed
)
{
    int validMoves[8];

    // Get all legal cards
    int count = getValidMoves(
        hands, player, played, leadSuit, validMoves
    );

    if (count == 0)
    {
        return -1;
    }

    // Find the lowest legal card
    int lowestCard = validMoves[0];

    for (int i = 1; i < count; i++)
    {
        int index = validMoves[i];

        if (hands[player][index].rank <
            hands[player][lowestCard].rank)
        {
            lowestCard = index;
        }
    }

    // If playing first, choose the lowest card
    if (cardsPlayed == 0)
    {
        return lowestCard;
    }

    // Find the player currently winning
    int currentWinner = findCurrentWinner(
        trickCards,
        trickPlayers,
        cardsPlayed,
        leadSuit,
        trumpSuit
    );

    // Find our teammate
    int partner = (player + 2) % 4;

    // If our teammate is winning, play the lowest card
    if (currentWinner == partner)
    {
        return lowestCard;
    }

    // Find the position of the winning card
    int winnerPosition = -1;

    for (int i = 0; i < cardsPlayed; i++)
    {
        if (trickPlayers[i] == currentWinner)
        {
            winnerPosition = i;
            break;
        }
    }

    if (winnerPosition == -1)
    {
        return lowestCard;
    }

    struct card currentWinningCard =
        trickCards[winnerPosition];

    // Find the strongest legal card that can beat it
    int bestWinningCard = -1;
    int bestPriority = -1;

    for (int i = 0; i < count; i++)
    {
        int index = validMoves[i];

        struct card candidate = hands[player][index];

        if (cardBeats(
            candidate,
            currentWinningCard,
            leadSuit,
            trumpSuit
        ))
        {
            int priority;

            if (candidate.suit == trumpSuit)
            {
                priority = 2;
            }
            else if (candidate.suit == leadSuit)
            {
                priority = 1;
            }
            else
            {
                priority = 0;
            }

            if (bestWinningCard == -1 ||
                priority > bestPriority ||
                (priority == bestPriority &&
                 candidate.rank >
                 hands[player][bestWinningCard].rank))
            {
                bestWinningCard = index;
                bestPriority = priority;
            }
        }
    }

    // Play the winning card if possible
    if (bestWinningCard != -1)
    {
        return bestWinningCard;
    }

    // Otherwise, play the lowest legal card
    return lowestCard;
}



void updateScore(
    int tricksWon[2],
    int trumpTeam,
    int scores[2],
    int *specialDeal
)
{
    if (tricksWon[0] == tricksWon[1])
    {
        printf("\nThe deal is drawn!\n");
        printf("The next deal will be a special scoring deal.\n");

        *specialDeal = 1;
    }
    else
    {
        int winningTeam;

        if (tricksWon[0] > tricksWon[1])
        {
            winningTeam = 0;
        }
        else
        {
            winningTeam = 1;
        }

        printf("\nTeam %d wins the deal!\n", winningTeam + 1);

        if (*specialDeal == 1)
        {
            scores[winningTeam] += 2;
            printf("Special deal: 2 points awarded!\n");
            *specialDeal = 0;
        }
        else if (winningTeam == trumpTeam)
        {
            scores[winningTeam] += 1;
        }
        else
        {
            scores[winningTeam] += 2;
        }
    }

    printf("\n===== CURRENT SCORE =====\n");
    printf("Team 1: %d points\n", scores[0]);
    printf("Team 2: %d points\n", scores[1]);
}



int checkMatchWinner(int scores[2])
{
    if (scores[0] >= 10)
    {
        printf("\n========================\n");
        printf("       GAME OVER!\n");
        printf("   TEAM 1 IS THE WINNER!\n");
        printf("========================\n");

        return 1;
    }
    else if (scores[1] >= 10)
    {
        printf("\n========================\n");
        printf("       GAME OVER!\n");
        printf("   TEAM 2 IS THE WINNER!\n");
        printf("========================\n");

        return 2;
    }

    return 0;
}



void logActivity(char message[])
{
    FILE *file;

    file = fopen("game_log.txt", "a");

    if (file == NULL)
    {
        printf("Error opening log file!\n");
        return;
    }

    fprintf(file, "%s\n", message);

    fclose(file);
}



int main()
{
	struct card deck[32];
	struct card hands[4][8];
	srand(time(NULL));
        createDeck(deck);
	shuffleDeck(deck);	
        //First distribution
	distributeCards(deck,hands,0,0);

	printf("Your fisrt four cards: \n");
	displayPlayerHand(hands,0,4);
	
	//Select trump
	int trumpSuit = selectTrump();

	printf("You selected: %s as trump\n", suitNames[trumpSuit] );

	// Second distribution
	distributeCards(deck,hands,16,4);
        
	printf("Your complete hand: \n");
	displayPlayerHand(hands,0,8);

	int played[4][8] = {0};	
	int leadSuit = -1;

	// Testing card selection code
	int selected = selectHumanCard(hands, played, leadSuit);

	played[0][selected] = 1;

	printf("\nYou played: %s of %s\n",
       		rankNames[hands[0][selected].rank],
       		suitNames[hands[0][selected].suit]);

	leadSuit = hands[0][selected].suit;


	// Test player 2 (computer)
	
	/*int selectedPlayer2 = selectComputerCard(
    	hands, 1, played, leadSuit);

	played[1][selected] = 1;

	printf("\nComputer Player 2 played: %s of %s\n",
       		rankNames[hands[1][selected].rank],
       		suitNames[hands[1][selected].suit]);
	
	leadSuit = hands[1][selected].suit;

	struct card trickCards[4];

	int players[4] = {0, 1, 2, 3};

	int leadSuit = 2;  // Hearts
	int trumpSuit = 3;  // Spades

	// Player 1: King of Hearts
	trickCards[0].rank = 6;
	trickCards[0].suit = 2;

	// Player 2: 7 of Hearts
	trickCards[1].rank = 0;
	trickCards[1].suit = 2;

	// Player 3: Ace of Hearts
	trickCards[2].rank = 7;
	trickCards[2].suit = 2;

	// Only three cards have been played
	int winner = findCurrentWinner(
    	trickCards, players, 3, leadSuit, trumpSuit);

	printf("Current winning player: Player %d\n",winner + 1);*/
	
	struct card trickCards[4];
	int trickPlayers[4] = {0, 1, 2, 3};
	int partnerSelected = partnerStrategy(
    	hands,
    	2,
    	played,
    	leadSuit,
    	trumpSuit,
    	trickCards,
    	trickPlayers,
    	3
	);	

	
	
	//  TEST OPPONENT STRATEGY

	printf("\n===== OPPONENT STRATEGY TEST =====\n");

	// Create a separate played-card tracker for this test
	int Played[4][8] = {0};

	// Create a trick with three cards already played
	struct card TrickCards[4];

	int TrickPlayers[4] = {2, 3, 0};

	// Use the first card of each player's hand
	TrickCards[0] = hands[2][0];  // Player 3
	TrickCards[1] = hands[3][0];  // Player 4
	TrickCards[2] = hands[0][0];  // Player 1

	// Mark those cards as already played
	Played[2][0] = 1;
	Played[3][0] = 1;
	Played[0][0] = 1;

	// The first card determines the lead suit
	int LeadSuit = TrickCards[0].suit;

	// Player 2 makes a strategic decision
	int opponentSelected = opponentStrategy(
    		 hands,
   		 1,
   		 Played,
   		 LeadSuit,
   		 trumpSuit,
   		 TrickCards,
   		 TrickPlayers,
   		 3
		);

	// Display Player 2's selected card
	if (opponentSelected != -1)
	{
   		 printf("Computer Player 2 selected: %s of %s\n",
       		 rankNames[hands[1][opponentSelected].rank],
       		 suitNames[hands[1][opponentSelected].suit]);
	}
	else
	{
   		 printf("No valid card available.\n");
	}

	
	
	//  SPECIAL SCORING TEST

	printf("\n===== SPECIAL SCORING TEST =====\n");

	int testScores[2] = {0, 0};
	int testSpecialDeal = 0;
	int testTrumpTeam = 0;

	// First deal: Draw
	int testTricks1[2] = {4, 4};

	updateScore(
   		 testTricks1,
    		 testTrumpTeam,
    		 testScores,
    		 &testSpecialDeal
		);

	// Second deal: Team 2 wins
	int testTricks2[2] = {3, 5};

	updateScore(
    		testTricks2,
    		testTrumpTeam,
    		testScores,
    		&testSpecialDeal
		);

 	
	//  MATCH WINNER TEST

	printf("\n===== MATCH WINNER TEST =====\n");

	int testMatchScores[2] = {8, 10};

	int matchResult = checkMatchWinner(testMatchScores);

	if (matchResult == 0)
	{
   		 printf("The match is still continuing.\n");
	}
	else
	{
   		 printf("Winning team: Team %d\n", matchResult);
	}




	// FILE HANDLING TEST

	printf("\n===== FILE HANDLING TEST =====\n");

	logActivity("Omi Game Started");

	logActivity("Player 1 selected Hearts as trump");

	logActivity("Player 1 played Ace of Spades");

	logActivity("Player 2 played King of Spades");

	logActivity("Player 3 won the trick");

	logActivity("Team 1 won the deal");

	logActivity("Team 1 received 1 point");

	printf("Game activities saved successfully!\n");

	
	return 0;	
}
