#include <iostream>

int main() {
    
    std::cout << "Willkommen beim BlackJack\n";

    int Player_Coins = 1000;
    std::cout << "Coins: " << Player_Coins << "\n";

    int Player_Bet = 0;
    std::cout << "Wie viel Coins möchten sie setzen? ";
    std::cin >> Player_Bet;
    Player_Coins = Player_Coins - Player_Bet;
    std::cout << "Du hast verloren :( Dir bleiben " << Player_Coins << " Übrig\n";
    


}