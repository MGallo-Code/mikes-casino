//
// Created by moses on 2/25/2023.
//

#ifndef M2OEP_MAGALLO_INPUTHANDLER_H
#define M2OEP_MAGALLO_INPUTHANDLER_H

#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

class InputHandler {
public:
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

    // Get integer input from user
    // - prompt: String prompt that is shown as directions for the input
    // - min: minimum accepted int
    // - max: maximum accepted int
    // - Return: Returns validated integer input
    static string get_new_username(vector<string>& existing_usernames);

    // Checks to make sure string isn't just spaces
    static bool has_content(string input);

    // Checks to see if there are spaces in the string
    static bool has_space(string input);

    // Returns true if input string has only number characters
    static bool has_only_numeric(string input);

    // Strips whitespace from ends of the string for character input
    static string trim_whitespace(string input);
};


#endif //M2OEP_MAGALLO_INPUTHANDLER_H
