# Blackjack in C++

A Blackjack game for the console, written in C++.
This was my very first coding project. I built it lesson by lesson while learning the basics,
so the git history is basically my learning diary.

Started: November 5, 2026

## Features

- Start with 1000 coins
- Pick your bet: 50, 150, 300 or 500 coins
- Hit or stand
- Aces count as 11 or 1, whatever keeps you alive
- Blackjack pays 3:2
- Dealer draws until 17
- Game over when you can't afford the smallest bet anymore

The game text is in German.

## Coming soon

- Real cards instead of random numbers (the `Card` class is already waiting)
- Shoe with 6 decks and a cut card
- Double, split and insurance

## Controls

- `1` - `4` Choose your bet
- `1` Hit
- `2` Stand

Confirm every input with Enter.

## How to run

You need CMake (3.20 or newer) and a C++20 compiler. Then run this in the project folder:

    cmake -S . -B build
    cmake --build build
    ./build/blackjack

On Windows the program is `build\Debug\blackjack.exe` (or just open the folder in Visual Studio).

The cards are random, the dealer is not your friend.
