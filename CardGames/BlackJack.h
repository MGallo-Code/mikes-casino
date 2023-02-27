//
// Created by Michael Gallo on 1/31/23.
//

#ifndef M1OP_MAGALLO_BLACKJACK_H
#define M1OP_MAGALLO_BLACKJACK_H

#include <map>
#include "CardGame.h"

class BlackJack : public CardGame {
private:
    Hand dealer_hand;
    int MAX_SCORE = 21;
    int WIN_PRIZE = 10;

    // Maps card number to the value that the card holds
    map<int, int> card_values {
        // Ace (default value 11, changes to 1 in code if bust)
        {1, 11},
        // Number cards
        {2, 2}, {3, 3}, {4, 4}, {5, 5},
        {6, 6}, {7, 7}, {8, 8}, {9, 9}, {10, 10},
        // Jack
        {11, 10},
        // Queen
        {12, 10},
        // King
        {13, 10}
    };
public:
    // Default constructor, initializes game's name
    BlackJack();

    // Runs required functions to play blackjack game
    // users: Map containing each user's username + winnings
    // current_user: string representing map key to user
    void play_game(map<string, int>& users, string& current_user) override;

    // Runs required functions to complete a single term,
    // - i.e. player_turn, and plays for dealer
    void complete_turn() override;

    // Displays player's deck, requests input on what to do
    bool player_turn();

    // Dealer plays their turn
    void dealer_turn();

    // Calculates score when given a hand of cards (based on black jack rules)
    // - hand: Vector of cards
    // - return: integer representing the score for given hand
    int calculate_score(Hand& hand);

    /* Checks conditions using the user's + dealer's hand,
     * Figures out which condition is relevant, and displays game results to user
     * Returns: True if player won
     */
    bool evaluate_winner();
};


#endif //M1OP_MAGALLO_BLACKJACK_H
