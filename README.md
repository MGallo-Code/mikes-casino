# M1OP-magallo
Author: *Michael Gallo*

## Program Summary

This program is a ASCII-based Casino simulator, where the user can play as many games as they want against the
dealer in BlackJack or War. The player can also bet money and create their own user. The user interface (once run), should tell the user everything that they 
need to know about the game.

## List of Concepts Used

### Classes
- *CardGame*
  - Has 2 fields, 4 non-getter/setter/constructor/destructor methods
  - ***CardGame.h***
    - ```CardGame Class
      class CardGame {
      public:
        Deck deck;
        vector<Card> player_hand;
      private:
        ...
        void draw_cards(vector<Card> &hand, int num_cards);
        static void display_hand(vector<Card>& hand);
        static bool play_again();
        static char get_char_input(const string& prompt, vector<char> valid_choices);
      };
      ```
- *BlackJack*
  - Has 4 fields, 5 non-getter/setter/constructor/destructor methods
  - ***BlackJack.h***
    - ```BlackJack Class
      class BlackJack : CardGame {
      public:
        vector<Card> dealer_hand;
        int MAX_SCORE = 21;
        int DEALER_GOAL = 18;
        map<int, int> card_values {
          // Ace (default value 11, changes to 1 in code if bust)
          {1, 11},
          // Number cards
          {2, 2}, {3, 3}, {4, 4}, {5, 5},
          {6, 6}, {7, 7}, {8, 8}, {9, 9}, {10, 10},
          // Jack
          {11, 10},
          // Queen
          {12, 10},
          // King
          {13, 10}
        };
      private:
        void play_game();
        void play_turn();
        bool player_turn();
        int calculate_score(vector<Card>& hand);
        void evaluate_winner();
      };
      ```
- *Deck*
  - Has only 1 field, but 4 non-getter/setter/constructor/destructor methods
  - ***Deck.h***
    - ```Deck Class
      class Deck {
      private:
        vector<Card> cards;
      public:
        ...
        Card draw_card();
        void reset_deck();
        void shuffle_deck();
        static void sort_hand(vector<Card>& hand);
      };
      ```
### Overloaded Operators
- ***Card.h: 41***
  - ```Card Overloaded Operator #1
    friend bool operator <(const Card& lhCard, const Card& rhCard);
    ```
  - Used before displaying a hand to make cards easier to read
    - ```Overloaded Operator Usage
      (Deck.cpp: 46-48)
      
      ...
      
      void Deck::sort_hand(vector<Card>& hand) {
        std::sort(hand.begin(), hand.end());
      }
      
      ...
      ```
- ***Card.h: 44***
  - ```Card Overloaded Operator #2
    friend std::ostream& operator<<(std::ostream &os, const Card &card);
    ```
  - Not used in submitted program, mostly useful for debugging!
### Enumerated type
- ***Card.cpp: 12***
  - ```enum
    enum Suit { SPADES, DIAMONDS, CLUBS, HEARTS };
    ```
### Struct
- ***Card.h: 16***
  - ```struct
    struct Card {
      ...
    }
    ```

## Bugs

This is not necessarily a current bug, but I had to replace the unicode symbols for suits with the suit letter, as they always worked on Apple 
computers, but didn't always work on Windows computers.

## Future Work

For the future, I left space to add inheritance to the project. I plan on adding more games 
as the modules progress, such as go fish, or poker. I also intend to add a system of gambling,
(read/writing to file) which will add a whole different aspect to the program.

## Citations

Randomizing a vector `Deck.cpp: 42-43`:

```code
unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
```

**Source**: https://stackoverflow.com/questions/23884866/c-random-number-generation-not-random

## Grade Earned

I'm not usually one to reach for high grades, but I feel that I've earned a 100% in this project,
given that I've met all of the project requirements and worked very hard on ensuring that the project looked good.
I feel personally that I've maintained a pretty good structure in my project, and with full comments to explain this as
well. The user interface during runtime is very legible, and shouldn't break based on user input no matter what.

**Thank you for reading this, and I hope you enjoyed my project! If you'd like, I could definitely use suggestions for
further improvement!**