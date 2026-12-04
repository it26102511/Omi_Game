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



int main()
{
	struct card deck[32];
	struct card hands[4][8];
	srand(time(NULL));
        createDeck(deck);
	shuffleDeck(deck);	
        //First distribution
	/*distributeCards(deck,hands,0,0);

	printf("Your fisrt four cards: \n");
	displayPlayerHand(hands,0,4);
	
	//Select trump
	int trumpSuit = selectTrump();

	printf("You selected: %s as trump\n", suitNames[trumpSuit] );*/

	// Second distribution
	/*distributeCards(deck,hands,16,4);
        
	printf("Your complete hand: \n");
	displayPlayerHand(hands,0,8);

	int played[4][8] = {0};	
	int leadSuit = -1;*/

	// Testing card selection code
	/*int selected = selectHumanCard(hands, played, leadSuit);

	played[0][selected] = 1;

	printf("\nYou played: %s of %s\n",
       		rankNames[hands[0][selected].rank],
       		suitNames[hands[0][selected].suit]);

	leadSuit = hands[0][selected].suit;*/


	// Test player 2 (computer)
	
	/*int selectedPlayer2 = selectComputerCard(
    	hands, 1, played, leadSuit);

	played[1][selected] = 1;

	printf("\nComputer Player 2 played: %s of %s\n",
       		rankNames[hands[1][selected].rank],
       		suitNames[hands[1][selected].suit]);
	
	leadSuit = hands[1][selected].suit;*/

	struct card trickCards[4];

	int players[4] = {0, 1, 2, 3};

	int leadSuit = 2;   // Hearts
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

	printf("Current winning player: Player %d\n",winner + 1);	


	return 0;	
}
