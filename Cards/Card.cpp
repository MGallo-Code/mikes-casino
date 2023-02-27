//
// Created by Michael Gallo on 1/22/23.
//

#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include "Card.h"

using namespace std;

// Maps card number to the value that the card holds
map<int, string> card_numbers {
        // Ace (default value 11, changes to 1 in code if bust)
        {1, "A"},
        // Jack
        {11, "J"},
        // Queen
        {12, "Q"},
        // King
        {13, "K"}
};

// Maps card suit to suit symbol
map<int, string> card_suits {
        // SPADES
        {0, "S"},
        // DIAMONDS
        {1, "D"},
        // CLUBS
        {2, "C"},
        // HEARTS
        {3, "H"}
};

Card::Card() {
    this->suit = Suit::SPADES;
    this->number = 1;
}

Card::Card(Suit suit, int number) {
    this->suit = suit;
    if (number < MIN_CARD || number > MAX_CARD) {
        cout << "=~=~=~=~=~=~=~= ERROR! =~=~=~=~=~=~=~=" << endl;
        cout << "Invalid card number (0-13): " + to_string(number) << endl;
        cout << "=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~" << endl;
    }
    this->number = number;
}

int Card::get_card_number() const {
    return this->number;
}

Suit Card::get_card_suit() const {
    return this->suit;
}

string Card::get_formatted_num() const {
    // If there is no key in map for formatting card numbers
    if (card_numbers.find(this->number) == card_numbers.end()) {
        return to_string(this->number);
    }
    return card_numbers[this->number];
}

string Card::get_formatted_suit() const {
    return card_suits[this->suit];
}

bool operator <(const Card& lhCard, const Card& rhCard) {
    if (lhCard.suit < rhCard.suit) {
        return true;
    }
    else if (lhCard.suit > rhCard.suit) {
        return false;
    } // If cards have the same suit, compare by number
    else {
        // If card is an Ace (number == 1), set number to 14 instead (so it's higher than a king)
        int lhCardNum = (lhCard.number == 1) ? 14 : lhCard.number;
        int rhCardNum = (rhCard.number == 1) ? 14 : rhCard.number;
        // Compare number
        if (lhCardNum < rhCardNum) {
            return true;
        }
        return false;
    }
}

bool operator >(const Card& lhCard, const Card& rhCard) {
    // If card is an Ace (number == 1), set number to 14 instead (so it's higher than a king)
    int lhCardNum = (lhCard.number == 1) ? 14 : lhCard.number;
    int rhCardNum = (rhCard.number == 1) ? 14 : rhCard.number;
    // Compare number
    if (lhCardNum > rhCardNum) {
        return true;
    }
    return false;
}

bool operator ==(const Card& lhCard, const Card& rhCard) {
    // If card is an Ace (number == 1), set number to 14 instead (so it's higher than a king)
    int lhCardNum = (lhCard.number == 1) ? 14 : lhCard.number;
    int rhCardNum = (rhCard.number == 1) ? 14 : rhCard.number;
    // Compare number
    if (lhCardNum == rhCardNum) {
        return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream& outs, const Card& card) {
    outs << endl << "   __________" << endl;
    outs << "   | " << left << setw(4) << card.get_formatted_num();
    outs << right << setw(4) << card.get_formatted_suit() << " |" << endl;
    outs << "   |        |" << endl << "   |        |" << endl << "   |        |" << endl;
    cout << setfill('_') << "   |_" << left << setw(4) << card.get_formatted_suit();
    cout << right << setw(4) << card.get_formatted_num() << "_|" << setfill(' ') << endl;
    return outs;
}