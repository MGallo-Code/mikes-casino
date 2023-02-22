//
// Created by Michael Gallo on 1/22/23.
//

#ifndef M1OP_MAGALLO_DECK_H
#define M1OP_MAGALLO_DECK_H

#include <vector>
#include "Hand.h"

using namespace std;

struct Deck : public Hand {
public:
    // Default constructor
    //  - Creates deck with one card for every number/suit combination
    Deck();

    // Clears deck, then re-adds cards (in order, Ace low) to deck
    void reset_deck();
};


#endif //M1OP_MAGALLO_DECK_H
