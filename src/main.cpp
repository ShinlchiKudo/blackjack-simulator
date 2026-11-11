#include <iostream>
#include <random>

int Zufallsgenerator() {
    static std::mt19937 Maschine(std::random_device{}());
    std::uniform_int_distribution<int> Wuerfel(1, 13);
    return Wuerfel(Maschine);
}

int Zufallsgenerator_Rank() {
    int your_card = Zufallsgenerator();
    std::cout << "Deine Karte ist: " << your_card << "\n";

    if (your_card == 1) {
        return 11;
    } else if (your_card > 10) {
        return 10;
    } else {
        return your_card;
    }
}

int Bet_Menu() {
    std::cout << "Wie viel Coins möchten sie setzen?\n(1) = 50 Coins    (2) = 150 Coins   (3) = 300 Coins    (4) = 500 Coins\n";

    int PlayerCoinInput = 0;
    std::cin >> PlayerCoinInput;

    if (PlayerCoinInput == 1) {
        return 50;
    } else if (PlayerCoinInput == 2) {
        return 150;
    } else if (PlayerCoinInput == 3) {
        return 300;
    } else if (PlayerCoinInput == 4) {
        return 500;
    } else {
        std::cout << "Das war keine korrekte Eingabe\n";
        return 0;
    }
}

int main() {
    std::cout << "Willkommen beim BlackJack\n";

    int Wert_ausgabe = Zufallsgenerator_Rank();
    std::cout << "Dein Wert ist: " << Wert_ausgabe << "\n";

    int Player_Coins = 1000;

    while (Player_Coins >= 50) {
        std::cout << "Coins: " << Player_Coins << "\n";
        int Player_Bet = Bet_Menu();

        if (Player_Bet > Player_Coins) {
            std::cout << "Nicht genügend Coins\n";
        } else if (Player_Bet > 0) {
            Player_Coins = Player_Coins - Player_Bet;
            std::cout << "Du hast verloren :( Dir bleiben " << Player_Coins
                      << " Übrig\n\n";
        }
    }

    std::cout << "Game Over!\nBeginne neu.\n";
}