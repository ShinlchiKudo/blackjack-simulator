#include <iostream>
#include <random>

int Zufallsgenerator() { // Generates random Numbers, in this case the cards
    static std::mt19937 Maschine(std::random_device{}());
    std::uniform_int_distribution<int> Wuerfel(1, 13);
    return Wuerfel(Maschine);
}

int Zufallsgenerator_Rank() { // converts the card into its value
    int your_card = Zufallsgenerator();

    if (your_card == 1) {
        return 11;
    } else if (your_card > 10) {
        return 10;
    } else {
        return your_card;
    }
}

int Bet_Menu() { // The betting menu of the game
    std::cout << "Wie viel Coins möchten sie setzen?\n(1) = 50 Coins    (2) = 150 Coins   (3) = 300 Coins    (4) = 500 Coins\n";

    int PlayerCoinInput = 0;
    std::cin >> PlayerCoinInput;
    std::cout << "\n";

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
    std::cout << "Willkommen beim BlackJack\n\n";

    int Player_Coins = 1000; // amount of coins

    while (Player_Coins >= 50) {
        std::cout << "Coins: " << Player_Coins << "\n\n";
        int Player_Bet = Bet_Menu();

        if (Player_Bet > Player_Coins) {
            std::cout << "Nicht genügend Coins\n";
        } else if (Player_Bet > 0) {
            int Player_Hand = Zufallsgenerator_Rank() + Zufallsgenerator_Rank(); // determines the starting hand
            std::cout << "Spieler: " << Player_Hand << "\n";

            int Dealer_Hand = Zufallsgenerator_Rank(); // Draws dealers hand
            std::cout << "Dealer: " << Dealer_Hand << "\n\n";

            int Player_Turn = 0; // It's the players turn
            std::cout << "(1) Hit       (2) Stand\n";
            std::cin >> Player_Turn;

            while (Player_Turn == 1) {
                int Player_Hit = Zufallsgenerator_Rank();
                std::cout << "Deine Zusatzkarte ist: " << Player_Hit << "\n\n";
                Player_Hand = Player_Hand + Player_Hit;
                std::cout << "Spieler: " << Player_Hand << "\n\n";
                std::cout << "Dealer: " << Dealer_Hand << "\n\n";

                if (Player_Hand > 21) {
                    break;
                }
                std::cout << "(1) Hit       (2) Stand\n";
                std::cin >> Player_Turn;
            }

            if (Player_Hand > 21) {
                Player_Coins = Player_Coins - Player_Bet;
                std::cout << "Bust! Du hast mit " << Player_Hand << " verloren :( Dir bleiben " << Player_Coins << " Übrig\n\n";
            } else if (Player_Turn == 2) {
                while (Dealer_Hand < 17) {
                    int Dealer_Draw = Zufallsgenerator_Rank();
                    std::cout << "Dealer zieht: " << Dealer_Draw << "\n";
                    Dealer_Hand = Dealer_Hand + Dealer_Draw;
                    std::cout << "Dealer: " << Dealer_Hand << "\n\n";
                }
                if (Dealer_Hand > 21) {
                    Player_Coins = Player_Coins + Player_Bet;
                    std::cout << "Dealer Busted! Du gewinnst " << Player_Bet << " Coins\nGesamt: " << Player_Coins << "\n\n";
                } else if (Player_Hand > Dealer_Hand) {
                    Player_Coins = Player_Coins + Player_Bet;
                    std::cout << Player_Bet << " Gewonnen! Gesamt: " << Player_Coins << "\n\n";
                } else if (Player_Hand == Dealer_Hand) {
                    std::cout << "Push!\n\n";
                } else {
                    Player_Coins = Player_Coins - Player_Bet;
                    std::cout << "Du hast verloren! :( Dir bleiben " << Player_Coins << " Übrig\n\n";
                }
            } else {
                std::cout << "Invalid\n";
            }
        }
    }

    std::cout << "Game Over!\nBeginne neu.\n";
}