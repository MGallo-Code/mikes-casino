//
// Created by Michael Gallo on 1/23/23.
//
#include <iostream>
#include <algorithm>

#include "CardGame.h"

string CardGame::get_game_name() {
    return this->game_name;
}

// Strips whitespace from ends of the string for character input
string trim_whitespace(string input) {
    while (input.length() > 0 && isspace(input.at(0))) {
        input = input.substr(1, input.length() - 1);
    }
    while (input.length() > 0 && isspace(input.at(input.length() - 1))) {
        input = input.substr(0, input.length() - 1);
    }
    return input;
}

bool CardGame::play_again() {
    string prompt = "Press enter for menu, or type y to play again!: ";
    vector<char> valid_inputs {'y', ' '};
    char user_input = get_char_input(prompt, valid_inputs);
    if ('y' == user_input) {
        return true;
    }
    return false;
}


// STATIC
char CardGame::get_char_input(const string& prompt, vector<char> valid_choices) {
    // Will return ' ' when user hits enter if ' ' is in valid choices
    bool allow_returns = std::count(valid_choices.begin(), valid_choices.end(), ' ');
    string input;
    cout << prompt;
    // Loop until valid input is given
    while (true) {
        getline(cin, input);
        // If input length is larger than 1 char, trim whitespace at edges
        if (input.length() > 1) {
            input = trim_whitespace(input);
        }

        // If the string is only spaces
        if (allow_returns && input.length() == 0) {
            return ' ';
        } else if (input.length() == 0) {
            cout << "Invalid input. " << prompt;
        } // If input is greater than one
        else if (input.length() > 1) {
            cout << "Invalid input. " << prompt;
        } // If input is not one of given selections
        else if (0 == std::count(valid_choices.begin(), valid_choices.end(), tolower(input.at(0)))) {
            cout << "Invalid input. " << prompt;
        } else {
            return tolower(input.at(0));
        }
    }
}