//
// Created by Michael Gallo on 2/22/23.
//

#ifndef M2OEP_MAGALLO_GOFISH_H
#define M2OEP_MAGALLO_GOFISH_H

#include "CardGame.h"

class GoFish : public CardGame {
private:
public:
    // Default constructor, initializes game's name
    GoFish();

    void play_game() override;

    void complete_turn() override;
};


#endif //M2OEP_MAGALLO_GOFISH_H
