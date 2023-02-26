//
// Created by Michael Gallo on 1/23/23.
//
#include <algorithm>
#include <iostream>
#include <sstream>
#include "CardGame.h"
#include "../Utilities/InputHandler.h"

string CardGame::get_game_name() {
    return this->game_name;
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