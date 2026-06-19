
#include <iostream>

#include "GameSystem.h"
#include <iostream>
#include <string>

int main() {
    GameSystem game;

    game.loadGameState("world.txt");

    std::cout << "========================================\n";
    std::cout << "               BARN BOSS                \n";
    std::cout << "========================================\n";

    std::string commandLine;
    
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, commandLine);

        if (commandLine == "exit") {
            game.saveGameState("world.txt");
            std::cout << "Goodbye!\n";
            break;
        }

        game.processCommand(commandLine);
        std::cout << "\n";
    }

    return 0;
}