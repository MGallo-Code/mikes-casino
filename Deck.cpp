//
// Created by Michael Gallo on 1/22/23.
//

#include <vector>
#include "Deck.h"

Deck::Deck() {
    this->reset_deck();
    this->shuffle_hand();
}

void Deck::reset_deck() {
    this->clear_hand();
    // Push every card to deck by looping through all card suits and numbers
    for (int curSuit = SPADES; curSuit <= HEARTS; curSuit++) {
        // Cast int to Suits enum
        Suit suit = static_cast<Suit>(curSuit);
        for (int num = MIN_CARD; num <= MAX_CARD; num++) {
            // Gives constructor parameters for Card, adds this new card in the vector
            this->cards.emplace_back(suit, num);
        }
    }
}