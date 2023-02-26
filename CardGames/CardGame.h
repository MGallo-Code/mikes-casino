//
// Created by Michael Gallo on 1/23/23.
//

#ifndef M1OP_MAGALLO_GAME_H
#define M1OP_MAGALLO_GAME_H

#include <map>
#include "../Cards/Deck.h"

class CardGame {
protected:
    string game_name;
    Deck deck;
    Hand player_hand;
public:
    CardGame() = default;
    virtual ~CardGame() = default;

    // Implemented differently for each game, to be overridden
    // users: Map containing each user's username + winnings
    // current_user: string representing map key to user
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
