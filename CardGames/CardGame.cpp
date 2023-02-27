//
// Created by Michael Gallo on 1/23/23.
//
#include <algorithm>
#include <iostream>
#include <sstream>
#include "CardGame.h"
#include "../Utilities/InputHandler.h"
#include "../Utilities/IOHandler.h"

string CardGame::get_game_name() {
    return this->game_name;
}

int CardGame::get_user_bet(map<string, int>& users, const string& current_user) {
    cout << endl << "=~=~=~=~=~=~=~=~=  Enter Your Bet!  =~=~=~=~=~=~=~=~=" << endl << endl;
    cout << "    You currently have: $" << users[current_user] << endl << endl;
    cout << "      If you win, will receive back the money you bet x2!" << endl;
    cout << "=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=" << endl;
    return InputHandler::get_int_input("How much would you like to bet?", 10, users[current_user]);
}

void CardGame::update_winnings(map<string, int>& users, const string& current_user, bool user_won, int user_bet) {
    // Evaluate winner, if player won: add winnings
    if (user_won) {
        users[current_user] += user_bet;
        cout << "    Your Winnings: $" << to_string(user_bet * 2) << endl;
    }// If player lost: subtract what they bet, ensure their balance doesn't go below the minimum
    else {
        users[current_user] -= user_bet;
        if (users[current_user] < MIN_CASH) {
            cout << "    Your balance was too low, so the casino graciously loaned you some cash!" << endl;
            users[current_user] = MIN_CASH;
        }
    }
    cout << "    Total Balance: $" << users[current_user] << endl << endl;
    // Save users to file
    IOHandler::save_users(users);
}

bool CardGame::play_again() {
    string prompt = "Press enter for menu, or type y to play again!: ";
    vector<char> valid_inputs {'y', ' '};
    char user_input = InputHandler::get_char_input(prompt, valid_inputs);
    if ('y' == user_input) {
        return true;
    }
    return false;
}