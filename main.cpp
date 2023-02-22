#include <iostream>
#include <vector>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "CardGames/GoFish.h"
#include "Card.h"

using namespace std;

const char CHAR_INT_BEGIN = '0';
const char EXIT_CHOICE = '0';
const string WINNINGS_FILE_PATH = "";

void start_menu();
int load_player_winnings();
void save_player_winnings();

int main() {
    start_menu();

    return 0;
}

int load_player_winnings() {
    return 600;
}

void save_player_winnings() {
    return;
}

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    // Load user's saved winnings
    int player_winnings = load_player_winnings();

    // Create list of available games
    vector<unique_ptr<CardGame>> card_games;
    // Push each game
    card_games.push_back(make_unique<BlackJack>());
    card_games.push_back(make_unique<GoFish>());

    // Set up valid choices for menu
    vector<char> valid_choices = {};
    valid_choices.push_back(EXIT_CHOICE);
    // Fill valid_choices with valid choice characters based on how many games there are
    for (int i = 0; i < card_games.size(); ++i) {
        // ADD 1 because choices start at 1, add to CHAR_INT_BEGIN to get integer version of char
        valid_choices.push_back(CHAR_INT_BEGIN + i + 1);
    }

    char choice = -1;
    while (choice != EXIT_CHOICE) {
        // Display menu
        cout << endl << "=~=~=~=~=  Welcome to Mike's Casino!  =~=~=~=~=" << endl << endl;
        cout << "  YOUR WINNINGS: $" << to_string(player_winnings) << endl;
        cout << "    Choose a game!" << endl;
        // START AT 1 because we don't want to display EXIT choice in the for loop
        for (int i = 1; i < valid_choices.size(); ++i) {
            cout << "        " << string(1, valid_choices.at(i)) << " - " << card_games.at(i - 1)->get_game_name()
                 << endl;
        }
        cout << "        " << string(1, EXIT_CHOICE) << " - Exit!" << endl << endl;

        // Get user's input
        // SUBTRACT 2 because we don't want to display EXIT choice
        choice = CardGame::get_char_input("Choose a game! (" + string(1, EXIT_CHOICE) + "-" +
                                          string(1, valid_choices.at(valid_choices.size() - 1)) + "): ", valid_choices);
        // Call overridden play_game method depending on game choice
        if (choice != EXIT_CHOICE) {
            // SUBTRACT 1 because game 1 is really game 0
            card_games.at(static_cast<int>(choice - CHAR_INT_BEGIN) - 1)->play_game(player_winnings);
        }

        // SAVE WINNINGS
        save_player_winnings();
    }
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}