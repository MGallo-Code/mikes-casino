//
// Created by Michael Gallo on 1/23/23.
//

#ifndef M1OP_MAGALLO_GAME_H
#define M1OP_MAGALLO_GAME_H

#include "../Cards/Deck.h"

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
};


#endif //M1OP_MAGALLO_GAME_H
