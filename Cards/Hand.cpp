//
// Created by Michael Gallo on 2/22/23.
//

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include "Hand.h"


Hand::Hand() {
    this->cards = vector<Card>();
}

void Hand::clear_hand() {
    this->cards.clear();
}

void Hand::display_hand() {
    // Sort hand
    this->sort_hand();
    // Print out visual of each card row by row
    int num_cards = this->get_num_cards();
    for (int i = 0; i < num_cards; i++) {
        cout << "    __________";
    }
    cout << endl;
    for (int i = 0; i < num_cards; i++) {
        cout << "    | " << left << setw(2) << this->cards[i].get_formatted_num();
        cout << right << "   " << this->cards[i].get_formatted_suit() << " |";
    }
    cout << endl;
    for (int i = 0; i < num_cards; i++) {
        cout << "    |        |";
    }
    cout << endl;
    for (int i = 0; i < num_cards; i++) {
        cout << "    |        |";
    }
    cout << endl;
    for (int i = 0; i < num_cards; i++) {
        cout << "    |        |";
    }
    cout << endl;
    for (int i = 0; i < num_cards; i++) {
        cout << setfill('_') << "    |_" << left << this->cards[i].get_formatted_suit() << "___";
        cout << right << setw(2) << this->cards[i].get_formatted_num() << "_|" << setfill(' ');
    }
    cout << endl;
}

void Hand::draw_cards(Hand& source, int num_cards) {
    for (int i = 0; i < num_cards; ++i) {
        // Only draw card if source still CONTAINS cards
        if (source.get_num_cards() > 0) {
            this->cards.push_back(source.pop_card());
        } else {
            cout << endl << "ERROR! Tried to draw card from empty deck" << endl << endl;
        }
    }
}

vector<Card>& Hand::get_cards() {
    return static_cast<vector<Card>&>(this->cards);
}

int Hand::get_num_cards() {
    return cards.size();
}

Card Hand::pop_card() {
    // Get card at front
    Card drawn_card = cards[0];
    // Remove card from front
    cards.erase(cards.begin());
    return drawn_card;
}

void Hand::shuffle_hand() {
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
}

void Hand::sort_hand() {
    std::sort(this->cards.begin(), this->cards.end());
}