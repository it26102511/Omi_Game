#include<stdio.h>

// Cards ranks
#define SEVEN 0
#define EIGHT 1
#define NINE 2
#define TEN 3
#define JACK 4
#define QUEEN 5
#define KING 6
#define ACE 7

// Cards suits
#define CLUBS 0
#define DIAMONDS 1
#define HEARTS 2
#define SPADES 3

// Creating a structure
struct card
{
	int rank;
	int suit;

};

int main()
{
	struct card myCard;
	
	myCard.rank = KING;
	myCard.suit = SPADES;

	printf("Card Rank : %d\n", myCard.rank);
	printf("Card Suit : %d\n", myCard.suit);

	return 0;

}
