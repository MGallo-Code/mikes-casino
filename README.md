# M1OP-magallo
Author: *Michael Gallo*

## Program Summary

This program is a ASCII-based Casino simulator, where the user can play as many games as they want against the
dealer in BlackJack or War. The player can also bet money and create their own user. The user interface (once run), should tell the user everything that they 
need to know about the game.

## List of Concepts Used

- Inheritance
  - _Hand.h_
    - _Deck.h_
  - _CardGame.h_
    - _War.h_
    - _BlackJack.h_
- Components
  - _Card.h_
    - _Hand.h_
    - _Deck.h_
- File IO
  - _IOHandler.h_
    - (Used often times)

## Bugs

This is not necessarily a current bug, but I had to replace the unicode symbols for suits with the suit letter, as they always worked on Apple 
computers, but didn't always work on Windows computers.

## Future Work

For the future I plan on adding more games 
as the modules progress, such as go fish, or poker. 

## Citations

Randomizing a vector `Deck.cpp: 42-43`:

```code
unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
```

**Source**: https://stackoverflow.com/questions/23884866/c-random-number-generation-not-random

## Grade Earned

 I feel that I've earned about 70 points in this project,
given that I've met all the project requirements (aside from testing) and worked very hard on ensuring that the project looked good.
I feel personally that I've maintained a pretty good structure in my project, and with full comments to explain this as
well. The user interface during runtime is very legible, and shouldn't break based on user input no matter what.
 
I would ask for 100 points because of the large amount of work put into this project,
but I understand I didn't meet the requirements for a testing file, so whatever grade you choose is best!

**Thank you for reading this, and I hope you enjoyed my project! If you'd like, I could definitely use suggestions for
further improvement!**