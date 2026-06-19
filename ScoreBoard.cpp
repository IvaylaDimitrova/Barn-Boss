#include "Scoreboard.h"
#include <iostream>
#include <algorithm> 

void Scoreboard::showScoreboard(std::vector<Player*> players) {
    std::cout << "=== SCOREBOARD ===\n";

    if (players.empty()) {
        std::cout << "(No players registered yet)\n";
        return;
    }

    
    std::sort(players.begin(), players.end(), [](const Player* a, const Player* b) {
       
        if (a->checkScore() != b->checkScore()) {
            return a->checkScore() > b->checkScore();
        }

       
        if (a->checkBalance() != b->checkBalance()) {
            return a->checkBalance() > b->checkBalance();
        }

        
        return a->getId() < b->getId();
        });

    
    int rank = 1;
    for (const Player* p : players) {
        std::cout << rank << ". " << p->getUsername()
            << "   | Score: " << p->checkScore()
            << " | Balance: " << p->checkBalance() << "\n";
        rank++;
    }
}