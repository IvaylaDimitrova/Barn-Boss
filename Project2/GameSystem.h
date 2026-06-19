#pragma once
#include "User.h"
#include "Player.h"
#include "Market.h"
#include "TaskBoard.h"
#include <vector>
#include <string>

class GameSystem {
private:
    std::vector<User*> allUsers;       
    std::vector<Player*> playersOnly;  

    User* currentUser;                 

    Market market;
    TaskBoard taskBoard;

    bool hasTaskManager;
    bool hasMarketManager;
    int nextUserId;                   

    User* findUserByUsername(const std::string& username) const;

public:
    GameSystem();
    ~GameSystem(); 


    void registerUser(const std::string& username, const std::string& password, const std::string& type);
    void login(const std::string& username, const std::string& password);
    void logout();
    void processCommand(const std::string& commandLine);

    void saveGameState(const std::string& filename);
    void loadGameState(const std::string& filename);

    User* getCurrentUser() const;
};