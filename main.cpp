#include <iostream>
#include <vector>
#include <fstream>
#include <map>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "CardGames/GoFish.h"
#include "Cards/Card.h"
#include "Utilities/InputHandler.h"
#include "Utilities/IOHandler.h"

using namespace std;

const string NEW_USER = "Create New User";
const string EXIT_USER = "";
const int EXIT_CHOICE = 0;

void start_menu();
string choose_user(map<string, int>& users);

int main() {
    start_menu();

    return 0;
}

string choose_user(map<string, int>& users) {
    cout << endl << "=~=~=~=~=  Welcome to Mike's Casino!  =~=~=~=~=" << endl << endl;
    cout << "    Choose a user!" << endl;
    // Create temporary vector to save usernames to an index
    vector<string> usernames;
    // Populate vector with usernames
    // (Add exit choice as first username)
    usernames.push_back(EXIT_USER);
    usernames.push_back(NEW_USER);
    for (auto user : users) {
        usernames.push_back(user.first);
    }
    // START AT 1 because we don't want to display EXIT choice in the for loop
    for (int i = 1; i < usernames.size(); ++i) {
        cout << "        " << to_string(i) << " - " << usernames.at(i) << endl;
    }
    cout << "        " << to_string(EXIT_CHOICE) << " - Exit!" << endl << endl;
    // Get user's input between range of valid options
    int user_choice = InputHandler::get_int_input("Choose your user!", EXIT_CHOICE, usernames.size() - 1);
    // If user wants to create new user
    if (usernames.at(user_choice) == NEW_USER) {
        string selected_user = InputHandler::get_new_username(usernames);
        users[selected_user] = 50;
        IOHandler::save_users(users);
        return selected_user;
    }
    // Return username
    return usernames.at(user_choice);
}

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    // Load user's saved winnings
    map<string, int> users = IOHandler::load_users();
    string current_user = choose_user(users);
    // If user selected "EXIT" option
    if (current_user.empty()) {
        // Leave message
        cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
        return;
    }

    // Create list of available games
    vector<unique_ptr<CardGame>> card_games;
    // Push each game
    card_games.push_back(make_unique<BlackJack>());
    card_games.push_back(make_unique<GoFish>());

    int choice = -1;
    while (choice != EXIT_CHOICE) {
        // Display menu
        cout << endl << "=~=~=~=~=  Main Menu  =~=~=~=~=" << endl << endl;
        cout << " LOGGED IN AS: " << current_user << endl;
        cout << "  YOUR WINNINGS: $" << to_string(users[current_user]) << endl;
        cout << "    Choose a game!" << endl;
        // START AT 1 because we don't want to display EXIT choice in the for loop
        for (int i = 1; i <= card_games.size(); ++i) {
            cout << "        " << to_string(i) << " - " << card_games.at(i - 1)->get_game_name()
                 << endl;
        }
        cout << "        " << to_string(EXIT_CHOICE) << " - Exit!" << endl << endl;

        // Get user's input between range of valid options
        choice = InputHandler::get_int_input("Choose a game!", EXIT_CHOICE, card_games.size());
        // Call overridden play_game method depending on game choice
        if (choice != EXIT_CHOICE) {
            // SUBTRACT 1 because game 1 is really game 0
            card_games.at(choice - 1)->play_game(users, current_user);
        }
    }
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}