#include <iostream>
#include <vector>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "CardGames/GoFish.h"
#include "Card.h"

using namespace std;

const char CHAR_INT_BEGIN = '0';
const char EXIT_CHOICE = '0';

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    // Create list of available games
    vector<unique_ptr<CardGame>> card_games;
    // Push each game
    card_games.push_back(make_unique<BlackJack>());
    card_games.push_back(make_unique<GoFish>());

    char choice;
    vector<char> valid_choices = {};
    valid_choices.push_back(EXIT_CHOICE);
    // Fill valid_choices with valid choice characters based on how many games there are
    for (int i = 0; i < card_games.size(); ++i) {
        // ADD 1 because choices start at 1, add to CHAR_INT_BEGIN to get integer version of char
        valid_choices.push_back(CHAR_INT_BEGIN + i + 1);
    }
    do {
        // Display menu
        cout << endl << "=~=~=~=~=  Welcome to Mike's Casino!  =~=~=~=~=" << endl << endl;

        cout << "    Choose a game!" << endl << endl;
        // START AT 1 because we don't want to display EXIT choice in the for loop
        for (int i = 1; i < valid_choices.size(); ++i) {
            cout << "        " << string(1, valid_choices.at(i)) << " - " << card_games.at(i-1)->get_game_name() << endl;
        }
        cout << "        " << string(1, EXIT_CHOICE) << " - Exit!" << endl << endl;

        // Get user's input
        // SUBTRACT 2 because we don't want to display EXIT choice
        choice = CardGame::get_char_input("Choose a game! (" + string(1, EXIT_CHOICE) + "-" + string(1, valid_choices.at(valid_choices.size()-1)) + "): ", valid_choices);
        // Call overridden play_game method depending on game choice
        if (choice != EXIT_CHOICE) {
            // SUBTRACT 1 because game 1 is really game 0
            card_games.at(static_cast<int>(choice - CHAR_INT_BEGIN) - 1)->play_game();
        }
    } while (choice != EXIT_CHOICE);
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}

int main() {
    start_menu();

    return 0;
}
