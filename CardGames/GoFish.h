//
// Created by Michael Gallo on 2/22/23.
//

#ifndef M2OEP_MAGALLO_GOFISH_H
#define M2OEP_MAGALLO_GOFISH_H

#include "CardGame.h"

class GoFish : public CardGame {
private:
    Hand computerHand;
public:
    // Default constructor, initializes game's name
    GoFish();

    // Returns true if player wins
    void play_game(int& player_winnings) override;

    void complete_turn() override;
};


#endif //M2OEP_MAGALLO_GOFISH_H
