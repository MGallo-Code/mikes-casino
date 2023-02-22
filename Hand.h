//
// Created by Michael Gallo on 2/22/23.
//

#ifndef M1OP_MAGALLO_HAND_H
#define M1OP_MAGALLO_HAND_H

#include <vector>
#include "Card.h"
using namespace std;

class Hand {
protected:
    vector<Card> cards;
public:
    // Default constructor
    //  - Creates hand with no cards
    Hand();

    // Clears all cards from hand
    void clear_hand();

    // Prints all cards in given hand on screen
    void display_hand();

    // Picks card(s) from source hand, gives them to this->cards
    // - source: pointer to hand which card(s) will be drawn from
    // - num_cards: number of cards to draw
    void draw_cards(Hand& source, int num_cards);

    // Returns a reference to hand's cards
    vector<Card>& get_cards();

    // Returns number of cards in hand
    int get_num_cards();

    // Returns copy of card from top of deck, removes card from deck
    // - Return: Copy of Card taken from top of the deck
    Card pop_card();

    // Randomly shuffles cards
    void shuffle_hand();

    // Sorts cards (Ace high, Spades->Diamonds->Clubs->Hearts)
    void sort_hand();
};


#endif //M1OP_MAGALLO_HAND_H
