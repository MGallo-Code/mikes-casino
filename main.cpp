#include <iostream>
#include <vector>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "Card.h"

using namespace std;

const char EXIT_CHOICE = '0';

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    // Create list of available games
    vector<unique_ptr<CardGame>> card_games;
    // Push each game
    card_games.push_back(make_unique<BlackJack>());

    char choice;
    vector<char> valid_choices = {};
    // Fill valid_choices with valid choice characters based on how many games there are
    for (int i = 0; i < card_games.size(); ++i) {
        // ADD 1 because choices start at 1, add to '0' to get integer version of char
        valid_choices.push_back('0' + i + 1);
    }
    do {
        // Display menu
        cout << endl << "=~=~=~=~=  Welcome to Mike's Casino!  =~=~=~=~=" << endl << endl;
        cout << "    Choose a game!" << endl << endl;
        for (int i = 0; i < valid_choices.size(); ++i) {
            cout << "        " << string(1, valid_choices.at(i)) << " - " << card_games.at(i)->get_game_name() << endl;
        }
        cout << "        " << string(1, EXIT_CHOICE) << " - Exit!" << endl << endl;

        // Get user's input
        choice = CardGame::get_char_input("Choose a game! (" + string(1, EXIT_CHOICE) + "-" + string(1, valid_choices.at(valid_choices.size()-1)) + "): ", valid_choices);
        // Call overridden play_game method depending on game choice
        if (choice != EXIT_CHOICE) {
            // SUBTRACT 1 because game 1 is really game 0
            card_games.at(static_cast<int>(choice) - 1)->play_game();
        }
    } while (choice != EXIT_CHOICE);
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}

int main() {
    start_menu();

    return 0;
}
