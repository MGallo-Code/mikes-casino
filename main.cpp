#include <iostream>
#include <vector>
#include "CardGames/CardGame.h"
#include "CardGames/BlackJack.h"
#include "Card.h"

using namespace std;

// Constants to define menu choices
char BLACKJACK_CHOICE = '1';
char EXIT_CHOICE = '2';

// Starts internal loop that lets user choose a game to play until they would like to quit.
void start_menu() {
    char choice;
    do {
        // Display menu
        cout << endl << "=~=~=~=~=  Welcome to Mike's Casino!  =~=~=~=~=" << endl << endl;
        cout << "    Choose one of our games (More coming soon!)" << endl << endl;
        cout << "        " << string(1, BLACKJACK_CHOICE) << " - BlackJack" << endl
             << "        " << string(1, EXIT_CHOICE) << " - Exit!" << endl << endl;

        // Get user's input
        choice = CardGame::get_char_input("Choose a game! (" + string(1, BLACKJACK_CHOICE) + "-" + string(1, EXIT_CHOICE) + "): ",
                                          vector<char> { BLACKJACK_CHOICE, EXIT_CHOICE });
        // If user chooses to play blackjack, start a game!
        if (choice == BLACKJACK_CHOICE) {
            BlackJack black_jack;
            black_jack.play_game();
        }
    } while (choice != EXIT_CHOICE);
    // Leave message
    cout << endl << "=~=~=  Thanks for playing!  =~=~=" << endl;
}

int main() {
    start_menu();

    return 0;
}
