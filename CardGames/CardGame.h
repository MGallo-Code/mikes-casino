//
// Created by Michael Gallo on 1/23/23.
//

#ifndef M1OP_MAGALLO_GAME_H
#define M1OP_MAGALLO_GAME_H

#include <iostream>
#include <iomanip>
#include "../Deck.h"

class CardGame {
protected:
    string game_name;
    Deck deck;
    Hand player_hand;
public:
    CardGame() = default;
    virtual ~CardGame() = default;

    virtual void play_game(int& player_winnings) = 0;

    virtual void complete_turn() = 0;

    string get_game_name();

    // Prompts user to see if they want to play again
    // - Returns: true if player wishes to play again
    static bool play_again();

    // Get character input from user
    // - prompt: String prompt that is shown as directions for the input
    // - valid_choices: vector<char> containing all acceptable character inputs.
    //     - If char ' ' is in valid_choices, return (or whitespace) will be accepted
    // - Return: Returns validated char input
    //     - If user input is whitespace or return, program will return ' '
    static char get_char_input(const string& prompt, vector<char> valid_choices);

    // Get integer input from user
    // - prompt: String prompt that is shown as directions for the input
    // - min: minimum accepted int
    // - max: maximum accepted int
    // - Return: Returns validated integer input
    static int get_int_input(string prompt, int min, int max);
};


#endif //M1OP_MAGALLO_GAME_H
