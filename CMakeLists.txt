cmake_minimum_required(VERSION 3.24)
project(M2OEP_magallo)

set(CMAKE_CXX_STANDARD 17)

add_executable(M2OP_magallo main.cpp Card.cpp Deck.cpp CardGames/BlackJack.cpp CardGames/CardGame.cpp Hand.cpp CardGames/GoFish.cpp InputHandler.cpp)
