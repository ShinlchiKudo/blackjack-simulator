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

        // ===== Bet =====
        std::cout << "Coins: " << Player_Coins << "\n\n";
        int Player_Bet = Bet_Menu();

        if (Player_Bet > Player_Coins) {
            std::cout << "Nicht genügend Coins\n";
        } else if (Player_Bet > 0) {

            // ===== Player starting hand =====
            int player_first_card = Zufallsgenerator_Rank();
            int player_second_card = Zufallsgenerator_Rank();
            int Player_Hand = player_first_card + player_second_card;

            // count aces
            int Ace_Counter_ph = 0; // aces of the player that still count as 11
            if (player_first_card == 11) {
                Ace_Counter_ph = Ace_Counter_ph + 1;
            }
            if (player_second_card == 11) {
                Ace_Counter_ph = Ace_Counter_ph + 1;
            }

            // turn aces from 11 into 1 if needed
            while (Player_Hand > 21 && Ace_Counter_ph > 0) {
                Player_Hand = Player_Hand - 10;
                Ace_Counter_ph = Ace_Counter_ph - 1;
            }

            std::cout << "Spieler: " << player_first_card << ", " << player_second_card << "\nWert: " << Player_Hand << "\nAsse: " << Ace_Counter_ph << "\n";

            // ===== Blackjack check =====
            bool player_BJ_scan = false;
            if (Player_Hand == 21) {
                player_BJ_scan = true;
            }

            // ===== Dealer open card =====
            int Dealer_Hand = Zufallsgenerator_Rank();
            int Ace_Counter_d = 0; // aces of the dealer that still count as 11
            if (Dealer_Hand == 11) {
                Ace_Counter_d = Ace_Counter_d + 1;
            }

            std::cout << "Dealer: " << Dealer_Hand << "\nDealer Ace: " << Ace_Counter_d << "\n\n";

            // ===== Player turn =====
            int Player_Turn = 0;
            if (player_BJ_scan == false) {
                std::cout << "(1) Hit       (2) Stand\n";
                std::cin >> Player_Turn;
            }

            while (Player_Turn == 1) {

                // draw a card
                int Player_Hit = Zufallsgenerator_Rank();
                if (Player_Hit == 11) {
                    Ace_Counter_ph = Ace_Counter_ph + 1;
                }
                std::cout << "Deine Zusatzkarte ist: " << Player_Hit << "\n";

                // add the card, turn aces into 1 if needed
                Player_Hand = Player_Hand + Player_Hit;
                while (Player_Hand > 21 && Ace_Counter_ph > 0) {
                    Player_Hand = Player_Hand - 10;
                    Ace_Counter_ph = Ace_Counter_ph - 1;
                }

                std::cout << "Spieler: " << Player_Hand << "\nAsse: " << Ace_Counter_ph << "\n\n";
                std::cout << "Dealer: " << Dealer_Hand << "\n\n";

                // bust: stop asking
                if (Player_Hand > 21) {
                    break;
                }

                std::cout << "(1) Hit       (2) Stand\n";
                std::cin >> Player_Turn;
            }

            // ===== Result =====
            if (player_BJ_scan == true) {
                Player_Coins = Player_Coins + Player_Bet * 3 / 2;
                std::cout << "BlackJack! Du gewinnst " << Player_Bet * 3 / 2 << " Coins\nGesamt: " << Player_Coins << "\n\n";
            } else if (Player_Hand > 21) {
                Player_Coins = Player_Coins - Player_Bet;
                std::cout << "Bust! Du hast mit " << Player_Hand << " verloren :( Dir bleiben " << Player_Coins << " Übrig\n\n";
            } else if (Player_Turn == 2) {

                // ===== Dealer turn =====
                while (Dealer_Hand < 17) {

                    // draw a card
                    int Dealer_Draw = Zufallsgenerator_Rank();
                    if (Dealer_Draw == 11) {
                        Ace_Counter_d = Ace_Counter_d + 1;
                    }
                    std::cout << "Dealer zieht: " << Dealer_Draw << "\n";

                    // add the card, turn aces into 1 if needed
                    Dealer_Hand = Dealer_Hand + Dealer_Draw;
                    while (Dealer_Hand > 21 && Ace_Counter_d > 0) {
                        Dealer_Hand = Dealer_Hand - 10;
                        Ace_Counter_d = Ace_Counter_d - 1;
                    }

                    std::cout << "Dealer: " << Dealer_Hand << "\nDealer Ace: " << Ace_Counter_d << "\n\n";
                }

                // ===== Compare hands =====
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