#include <iostream>
#include <vector>
#include <fstream>
#include <map>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "CardGames/GoFish.h"
#include "Card.h"
#include "InputHandler.h"

using namespace std;

const string NEW_USER = "Create New User";
const string EXIT_USER = "";
const char CHAR_INT_BEGIN = '0';
const int EXIT_CHOICE = 0;
const string WINNINGS_FILE_PATH = "../user_dat.txt";

void start_menu();
string choose_user(map<string, int>& users);
string create_new_user(map<string, int>& users);
map<string, int> load_player_winnings();
void save_player_winnings(map<string, int> users);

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
        save_player_winnings(users);
        return selected_user;
    }
    // Return username
    return usernames.at(user_choice);
}

map<string, int> load_player_winnings() {
    // Open file
    ifstream in_file(WINNINGS_FILE_PATH);

    // Initialize users map
    map<string, int> users;

    // If file isn't open
    if (!in_file.is_open()) {
        cout << "Failed to open input file!" << endl;
        return users;
    }

    string username;
    int winnings;
    // Read user information into map
    while (in_file >> username >> winnings) {
        users[username] = winnings;
    }

    // Close file stream
    in_file.close();
    return users;
}

void save_player_winnings(map<string, int> users) {
    // Open file for writing
    ofstream out_file(WINNINGS_FILE_PATH);

    // If file isn't open return
    if (!out_file.is_open()) {
        cout << "Failed to open output file!" << endl;
        return;
    }

    for (auto user_data : users) {
        out_file << user_data.first << " " << user_data.second << endl;
    }
}

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    // Load user's saved winnings
    map<string, int> users = load_player_winnings();
    string current_user = choose_user(users);
    // If user selected "EXIT" option
    if (current_user.empty()) {
        // Leave message
        cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
        return;
    }
    int& player_winnings = users[current_user];

    // Create list of available games
    vector<unique_ptr<CardGame>> card_games;
    // Push each game
    card_games.push_back(make_unique<BlackJack>());
    card_games.push_back(make_unique<GoFish>());

    char choice = -1;
    while (choice != EXIT_CHOICE) {
        // Display menu
        cout << endl << "=~=~=~=~=  Main Menu  =~=~=~=~=" << endl << endl;
        cout << " LOGGED IN AS: " << current_user << endl;
        cout << "  YOUR WINNINGS: $" << to_string(player_winnings) << endl;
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
            card_games.at(choice - 1)->play_game(player_winnings);
        }

        // SAVE WINNINGS
        save_player_winnings(users);
    }
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}