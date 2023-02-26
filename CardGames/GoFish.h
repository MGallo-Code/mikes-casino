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

    // Runs required functions to play Go Fish game
    // users: Map containing each user's username + winnings
    // current_user: string representing map key to user
    void play_game(map<string, int>& users, string& current_user) override;

    void complete_turn() override;
};


#endif //M2OEP_MAGALLO_GOFISH_H
