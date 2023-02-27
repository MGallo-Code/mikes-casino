//
// Created by Michael Gallo on 2/22/23.
//

#ifndef M2OEP_MAGALLO_WAR_H
#define M2OEP_MAGALLO_WAR_H

#include "CardGame.h"

class War : public CardGame {
private:
    Hand dealer_hand;
public:
    // Default constructor, initializes game's name
    War();

    // Runs required functions to play Go Fish game
    // users: Map containing each user's username + winnings
    // current_user: string representing map key to user
    void play_game(map<string, int>& users, string& current_user) override;

    void complete_turn() override;

    bool evaluate_winner();
};


#endif //M2OEP_MAGALLO_WAR_H
