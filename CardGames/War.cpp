//
// Created by Michael Gallo on 2/22/23.
//

#include <iostream>
#include "War.h"

War::War() {
    this->game_name = "War";
}

void War::play_game(map<string, int>& users, string& current_user) {
    // Display rules to War
    cout << "Rules" << endl;

    do {
        // Get player's bets
        int user_bet = get_user_bet(users, current_user);

        // Clear hands and reset deck
        this->player_hand.clear_hand();
        this->dealer_hand.clear_hand();
        this->deck.reset_deck();
        this->deck.shuffle_hand();

        // Draw cards
        player_hand.draw_cards(deck, 26);
        dealer_hand.draw_cards(deck, 26);

        // While win condition hasn't been reached
        while (player_hand.get_num_cards() != 0 && dealer_hand.get_num_cards() != 0) {
            complete_turn();
        }
        // Evaluate winner and update user's winnings
        update_winnings(users, current_user, evaluate_winner(), user_bet);
    }// Check to ensure player wants to play again
    while (play_again());
}

void War::complete_turn() {

}