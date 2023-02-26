//
// Created by moses on 2/25/2023.
//

#include <algorithm>
#include <sstream>
#include "InputHandler.h"

char InputHandler::get_char_input(const string& prompt, vector<char> valid_choices) {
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

int InputHandler::get_int_input(string prompt, int min, int max) {
    string input;
    prompt = prompt + " (" + to_string(min) + "-" + to_string(max) + "): ";
    cout << prompt;
    // loop until valid input given
    while (true) {
        int int_input;
        getline(cin, input);
        // clear the input buffer
        cin.sync();
        input = trim_whitespace(input);

        // if no input
        if (input.length() == 0) {
            cout << "No input. " << prompt;
        }// if not numeric
        else if (!has_only_numeric(input) || has_space(input) || input.find('.') != -1 || input.find('-') != -1) {
            cout << "Invalid input. " << prompt;
        } else {
            std::stringstream ss;
            ss << input;
            ss >> int_input;
            if (int_input <= max && int_input >= min) {
                return int_input;
            } else {
                cout << "Invalid option. " << prompt;
            }
        }
    }
}

// Strips whitespace from ends of the string for character input
string InputHandler::trim_whitespace(string input) {
    while (input.length() > 0 && isspace(input.at(0))) {
        input = input.substr(1, input.length() - 1);
    }
    while (input.length() > 0 && isspace(input.at(input.length() - 1))) {
        input = input.substr(0, input.length() - 1);
    }
    return input;
}

// Checks to see if there are spaces in the string
bool InputHandler::has_space(string input) {
    for (int x = 0; x < input.length(); x++) {
        if (isspace(input.at(x))) {
            return true;
        }
    }
    return false;
}

// Returns true if input string has only number characters
bool InputHandler::has_only_numeric(string input) {
    for (int x = 0; x < input.length(); ++x) {
        // If character is of the alphabet
        if (isalpha(input.at(x))) {
            return false;
        }
    }
    return true;
}
