#include <iostream>

int main() {
    
    std::cout << "Willkommen beim BlackJack\n";

    int Player_Coins = 1000;
    std::cout << "Coins: " << Player_Coins << "\n";

    int Player_Bet = 0;
    std::cout << "Wie viel Coins möchten sie setzen?\n(1) = 150 Coins   (2) = 300 Coins    (3) = 500 Coins\n";
    
    int PlayerCoinInput = 0;
    std::cin >> PlayerCoinInput;

    if (PlayerCoinInput == 1) {
        Player_Bet = 150;
    } else if (PlayerCoinInput == 2) {
        Player_Bet = 300;
    } else if (PlayerCoinInput == 3) {
        Player_Bet = 500;
    } else {
        std::cout << "Das war keine korrekte Eingabe\n";
    }

    if (Player_Bet > Player_Coins) {
        std::cout << "Nicht genügend Coins\n";
    } else if (Player_Bet > 0) {
        Player_Coins = Player_Coins - Player_Bet;
        std::cout << "Du hast verloren :( Dir bleiben " << Player_Coins << " Übrig\n\n";
    }
    
    if (Player_Coins <= 0) {
        std::cout << "Game Over!\nBeginne neu.\n";
    }


}