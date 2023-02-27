//
// Created by Michael Gallo on 1/22/23.
//

#ifndef M1OP_MAGALLO_CARD_H
#define M1OP_MAGALLO_CARD_H

#include <string>

using namespace std;

enum Suit { SPADES, DIAMONDS, CLUBS, HEARTS };
const int MIN_CARD = 1;
const int MAX_CARD = 13;

struct Card {
private:
    Suit suit;
    int number;
public:
    // Default constructor
    Card();

    // Constructor #2, if number isn't within valid card range, throw error
    Card(Suit suit, int number);

    // Return: Card's number
    int get_card_number() const;

    // Return: Card's suit (enum/number)
    Suit get_card_suit() const;

    // Return: String, formatted version of a card's number (i.e. 11="J", 12="Q")
    std::string get_formatted_num() const;

    // Return: String, formatted version of a card's suit
    std::string get_formatted_suit() const;

    // Overloaded operator which allows sorting of Card vectors
    // - ORDER: 2-10->J->Q->K->A, SPADES->DIAMONDS->CLUBS->HEARTS
    friend bool operator <(const Card& lhCard, const Card& rhCard);

    // Overloaded operator which allows sorting of Card vectors
    // - ORDER: 2-10->J->Q->K->A
    friend bool operator >(const Card& lhCard, const Card& rhCard);

    // Overloaded operator which helps when comparing cards
    friend bool operator ==(const Card& lhCard, const Card& rhCard);

    // Overloaded operator which allows cout printing, useful for debugging.
    friend std::ostream& operator<<(std::ostream &os, const Card &card);
};


#endif //M1OP_MAGALLO_CARD_H
