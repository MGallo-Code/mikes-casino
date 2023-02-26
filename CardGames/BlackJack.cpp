//
// Created by Michael Gallo on 1/31/23.
//

#include "BlackJack.h"
#include "../Utilities/InputHandler.h"
#include "../Utilities/IOHandler.h"

// ========================================
// OVERRIDDEN FUNCTIONS

BlackJack::BlackJack() {
    this->game_name = "BlackJack";
}

void BlackJack::complete_turn() {
    // Player's turn, if player busts (player_turn returns false), skip dealer's turn
    bool player_bust = player_turn();

    // Dealer's turn
    // If player busted, they won't hit
    if (player_bust) {
        // Display dealer's hand
        cout << endl << "=~=~=  DEALER'S HAND  =~=~=" << endl;
        dealer_hand.display_hand();
        cout << endl << "Score: " << calculate_score(dealer_hand) << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    } // If player didn't bust, dealer takes turn
    else {
        dealer_turn();
    }
}

void BlackJack::dealer_turn() {
    // Calculate player's score so dealer knows when to stop playing
    int player_score = calculate_score(player_hand);
    int dealer_score = calculate_score(dealer_hand);
    // Display dealer's hand
    cout << endl << "=~=~=  DEALER'S HAND  =~=~=" << endl;
    dealer_hand.display_hand();
    cout << endl << "Score: " << dealer_score << endl;
    InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    // Draw one card while score is less than player score AND score is less than max score
    while (dealer_score < player_score && dealer_score < MAX_SCORE) {
        // Draw new card and update score
        dealer_hand.draw_cards(deck, 1);
        dealer_score = calculate_score(dealer_hand);
        // Display dealer's hand
        cout << endl << "=~=~=  DEALER'S HAND  =~=~=" << endl;
        dealer_hand.display_hand();
        cout << endl << "Score: " << dealer_score << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    }
}

void BlackJack::play_game(map<string, int>& users, string& current_user) {
    // Display rules only when entering blackjack from the menu
    cout << endl << "=~=~=~=~=~=~=~=~=~=  How to play  =~=~=~=~=~=~=~=~=~=" << endl << endl;
    cout << "    Blackjack is a game where players try to have a hand value of 21 or close to 21, without exceeding it." << endl <<
            "    You will compete against the dealer and try to beat the dealer's hand value." << endl <<
            "    Each player will receive 2 cards and can choose to hit for more or stand with their current hand." << endl <<
            "    The winner will receive $" << WIN_PRIZE << "!" << endl;
    cout << endl << "=~=~=~=~=~=~=~=~=~=  How do I win?  =~=~=~=~=~=~=~=~=~=" << endl << endl;
    cout << "    The player with the highest hand value under 21 wins." << endl << endl;
    cout << "=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=" << endl;
    InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    // Run game
    do {
        // Clear hands and reset deck
        this->player_hand.clear_hand();
        this->dealer_hand.clear_hand();
        this->deck.reset_deck();
        this->deck.shuffle_hand();

        // Draw cards
        player_hand.draw_cards(deck, 2);
        dealer_hand.draw_cards(deck, 2);

        // Play one round of turns
        complete_turn();
        // Evaluate winner, if player won: add winnings
        if (evaluate_winner()) {
            users[current_user] += WIN_PRIZE;
            IOHandler::save_users(users);
        }
        cout << "  YOUR WINNINGS: $" << users[current_user] << endl;
    }
    // Keep playing while player wants to continue
    while (play_again());
}

bool BlackJack::player_turn() {
    // Display hand
    cout << "=~=~=  YOUR HAND  =~=~=" << endl;
    player_hand.display_hand();
    cout << endl << "Score: " << calculate_score(player_hand) << endl;
    while (true) {
        // Return if player wants to end turn
        bool end_turn = ' ' == InputHandler::get_char_input("Type 'h' to draw another card, or enter to end your turn: ", vector<char>{'h', ' '});
        if (end_turn) {
            return false;
        }
        // Draw a new card (HIT ME!)
        player_hand.draw_cards(deck, 1);
        // Display hand
        cout << endl << "=~=~=  YOUR HAND  =~=~=" << endl;
        player_hand.display_hand();
        cout << endl << "Score: " << calculate_score(player_hand) << endl;
        // Calculate player score
        int player_score = calculate_score(player_hand);
        // If player gets 21, finish turn without busting
        if (player_score == MAX_SCORE) {
            // Tell player they got 21!
            cout << "=~=~=  YOUR HAND  =~=~=" << endl;
            player_hand.display_hand();
            cout << endl << "Score: " << calculate_score(player_hand) << endl;
            cout << "You got 21! ";
            InputHandler::get_char_input("Press enter to end your turn: ", vector<char>{' '});
            return false;
        } // If player gets over 21, finish turn busting
        else if (player_score > MAX_SCORE) {
            // Tell player they busted
            cout << "=~=~=  YOUR HAND  =~=~=" << endl;
            player_hand.display_hand();
            cout << endl << "Score: " << calculate_score(player_hand) << endl;
            cout << "You BUSTED! ";
            InputHandler::get_char_input("Press enter to end your turn: ", vector<char>{' '});
            return true;
        }
    }
}


// ======================

int BlackJack::calculate_score(Hand& hand) {
        vector<Card> cards = hand.get_cards();
        int score_sum = 0;
        int aces_in_hand = 0;
        // Loop through each card, adding their values to sum
        for (int i = 0; i < cards.size(); ++i) {
            // Get value based on number of card
            int card_val = card_values.at(cards.at(i).get_card_number());
            // Add value to sum
            score_sum += card_val;
            // If card is an ace, increase ace counter
            if (cards.at(i).get_card_number() == 1) {
                ++aces_in_hand;
            }
        }
        // While score is above 21 and there are aces in hand, set aces' values to 1 instead of 11 by subtracting 10
        while (score_sum > MAX_SCORE && aces_in_hand > 0) {
            score_sum -= 10;
            --aces_in_hand;
        }
        return score_sum;
}

bool BlackJack::evaluate_winner() {
    bool player_won = false;
    int player_score = calculate_score(player_hand);
    int dealer_score = calculate_score(dealer_hand);
    cout << endl << endl;
    // DRAW CONDITIONS
    if ((player_score == dealer_score) || (player_score > MAX_SCORE && dealer_score > MAX_SCORE)) {
        cout << "DRAW";
    }
    // PLAYER BUST
    else if (player_score > MAX_SCORE) {
        cout << "YOU BUSTED!";
    }
    // DEALER BUST
    else if (dealer_score > MAX_SCORE) {
        cout << "DEALER BUSTED!";
        player_won = true;
    } // HIGHER SCORE
    else if (player_score > dealer_score) {
        cout << "YOU WON!";
        player_won = true;
    } // LOWER SCORE
    else if (player_score < dealer_score) {
        cout << "YOU LOST!";
    } // To catch bugs!
    else {
        cout << "ERROR! SHOULD NOT BE HERE.";
    }
    cout << endl << "Final score: " << player_score << " (YOU) - " << dealer_score << " (DEALER)" << endl << endl << endl;
    return player_won;
}