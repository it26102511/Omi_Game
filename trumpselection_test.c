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


	return 0;	
}
