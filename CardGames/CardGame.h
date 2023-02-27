//
// Created by Michael Gallo on 1/23/23.
//

#ifndef M1OP_MAGALLO_GAME_H
#define M1OP_MAGALLO_GAME_H

#include <map>
#include "../Cards/Deck.h"

class CardGame {
protected:
    // User cannot go below $10
    const int MIN_CASH = 10;
    string game_name;
    Deck deck;
    Hand player_hand;
public:
    CardGame() = default;
    virtual ~CardGame() = default;

    /* Gets user's bet, user cannot bet an amount that they don't have, and they cannot bet 0
     * users: Map containing each user's username + winnings
     * current_user: string representing map key to current user
     * Returns: Amount (int) that the player would like to bet on this game
     */
    static int get_user_bet(map<string, int>& users, const string& current_user);

    /* Updates player's money based on results of the game
     * users: Map containing each user's username + winnings
     * current_user: string representing map key to current user
     * user_won: boolean, TRUE if player just won the game
     * user_bet: integer, the amount of money the user bet on this game
     */
    virtual void update_winnings(map<string, int>& users, const string& current_user, bool user_won, int user_bet);

    /* Implemented differently for each game, to be overridden
     * users: Map containing each user's username + winnings
     * current_user: string representing map key to user
     */
    virtual void play_game(map<string, int>& users, string& current_user) = 0;

    // Implemented differently for each game, to be overridden
    virtual void complete_turn() = 0;

    // Returns game_name
    string get_game_name();

    // Prompts user to see if they want to play again
    // - Returns: true if player wishes to play again
    static bool play_again();
};


#endif //M1OP_MAGALLO_GAME_H
