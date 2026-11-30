#include <stdio.h>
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


void displayDeck(struct card deck[])
{
	for (int i = 0; i<32; i++)
	{
		printf("%s of %s\n", rankNames[deck[i].rank], suitNames[deck[i].suit]);
	}
}

int main()
{
	struct card deck[32];
        createDeck(deck);
	printf("========== OMI CARD DECK ===========\n\n");
	displayDeck(deck);
	printf("Total number of crads: 32\n");

	return 0;	
}
