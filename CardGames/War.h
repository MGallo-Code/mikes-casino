//
// Created by Michael Gallo on 2/22/23.
//

#ifndef M2OEP_MAGALLO_WAR_H
#define M2OEP_MAGALLO_WAR_H

#include "CardGame.h"

class War : public CardGame {
private:
    // Number of cards to draw during a war
    const int WAR_CARD_AMT = 4;
    Hand dealer_hand;
public:
    // Default constructor, initializes game's name
    War();

    // Runs required functions to play Go Fish game
    // users: Map containing each user's username + winnings
    // current_user: string representing map key to user
    void play_game(map<string, int>& users, string& current_user) override;

    // Runs required functions to complete a single term,
    void complete_turn() override;

    // Called when two players draw equal cards
    bool declare_war();

    /* Checks conditions using the user's + dealer's hand,
     * Figures out which condition is relevant, and displays game results to user
     * Returns: True if player won
     */
    bool evaluate_winner();
};


#endif //M2OEP_MAGALLO_WAR_H
