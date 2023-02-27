//
// Created by Michael Gallo on 2/22/23.
//

#include <iostream>
#include "War.h"
#include "../Utilities/InputHandler.h"

War::War() {
    this->game_name = "War";
}

void War::play_game(map<string, int>& users, string& current_user) {
    // Display rules to War
    cout << endl << "=~=~=~=~=~=~=~=~=~=  How to play  =~=~=~=~=~=~=~=~=~=" << endl << endl;
    cout << "    The deck is initially shuffled and split between the two players." << endl;
    cout << "    Each player takes the top card from their deck and places it face up on the table between them." << endl <<
            "    The person with the highest-value card wins both cards, and gets to add those cards to the bottom of their deck." << endl <<
            "    If the players draw matching cards, a war is declared! In a war, each player draws 4 total cards," << endl <<
            "    and whoever’s first card is the highest gets to take all 4 of their opponent’s cards." << endl <<
            "    If the cards match during a war, a second war is declared." << endl;
    cout << endl << "    How do I win?" << endl;
    cout << "      A player wins when the other player runs out of cards or does not have enough cards for a WAR." << endl << endl;
    cout << "=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=" << endl;
    InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});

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
    // Create hand to hold cards for this round
    Hand round_cards;
    // Draw a card from each player
    round_cards.draw_cards(player_hand, 1);
    round_cards.draw_cards(dealer_hand, 1);
    // Display pulled cards
    cout << endl << "=~=~=  Dealer  =~=  ( You )  =~=~=" << endl;
    round_cards.display_hand();
    // If player card is bigger than dealer card
    if (round_cards.get_cards()[1] > round_cards.get_cards()[0]) {
        // Give both cards to player
        player_hand.draw_cards(round_cards, 2);
        cout << "  You won this round!" << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    } // If cards are EQUAL, declare war
    else if (round_cards.get_cards()[0] == round_cards.get_cards()[1]) {
        cout << "  A WAR has been declared!" << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        // If player wins war
        if (declare_war()) {
            player_hand.draw_cards(round_cards, 2);
        } else {
            dealer_hand.draw_cards(round_cards, 2);
        }
    } // If dealer card is bigger than player's
    else {
        // Give both cards to dealer
        dealer_hand.draw_cards(round_cards, 2);
        cout << "  You lost this round!" << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
    }
}

bool War::declare_war() {
    // If a player doesn't have enough cards to play war, they lost
    if (player_hand.get_num_cards() < WAR_CARD_AMT) {
        cout << "  You didn't have enough cards to participate in the war, YOU LOSE THE WAR!" << endl;
        dealer_hand.draw_cards(player_hand, player_hand.get_num_cards());
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        return false;
    } else if (dealer_hand.get_num_cards() < WAR_CARD_AMT) {
        cout << "  Dealer didn't have enough cards to participate in the war, YOU WIN THE WAR!" << endl;
        player_hand.draw_cards(dealer_hand, dealer_hand.get_num_cards());
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        return true;
    }
    // Create hand to hold user + dealer cards for this round
    Hand round_cards_player;
    Hand round_cards_dealer;
    // Draw a card from each player
    round_cards_player.draw_cards(player_hand, WAR_CARD_AMT);
    round_cards_dealer.draw_cards(dealer_hand, WAR_CARD_AMT);
    // Display pulled cards
    cout << endl << "=~=~=  Dealer's WAR hand  =~=~=" << endl;
    round_cards_dealer.display_hand();
    cout << "=~=~=  Your WAR hand  =~=~=" << endl;
    round_cards_player.display_hand();
    // If last player card is bigger than last dealer card
    if (round_cards_player.get_cards()[0] > round_cards_dealer.get_cards()[0]) {
        cout << "  YOU WIN THE WAR!" << endl;
        // Give all cards to player
        player_hand.draw_cards(round_cards_player, WAR_CARD_AMT);
        player_hand.draw_cards(round_cards_dealer, WAR_CARD_AMT);
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        return true;
    } // If cards are EQUAL
    else if (round_cards_player.get_cards()[WAR_CARD_AMT - 1] == round_cards_dealer.get_cards()[WAR_CARD_AMT - 1]) {
        cout << "  Another WAR has been declared!" << endl;
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        // If player won war
        if (declare_war()) {
            // Give all cards to player
            player_hand.draw_cards(round_cards_player, WAR_CARD_AMT);
            player_hand.draw_cards(round_cards_dealer, WAR_CARD_AMT);
            return true;
        } else {
            // Give all cards to dealer
            dealer_hand.draw_cards(round_cards_player, WAR_CARD_AMT);
            dealer_hand.draw_cards(round_cards_dealer, WAR_CARD_AMT);
            return false;
        }
    } // If dealer card is bigger than player's
    else {
        cout << "  YOU LOSE THE WAR!" << endl;
        // Give all cards to dealer
        dealer_hand.draw_cards(round_cards_player, WAR_CARD_AMT);
        dealer_hand.draw_cards(round_cards_dealer, WAR_CARD_AMT);
        InputHandler::get_char_input("Press enter to continue: ", vector<char>{' '});
        return false;
    }
}

bool War::evaluate_winner() {
    if (dealer_hand.get_num_cards() == 0) {
        cout << endl << endl << "YOU WON WAR!!" << endl;
        return true;
    } else {
        cout << endl << endl << "YOU LOST WAR!!" << endl;
        return false;
    }
}