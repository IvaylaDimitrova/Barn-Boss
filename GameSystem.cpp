#include "GameSystem.h"
#include "Scoreboard.h"
#include <iostream>
#include <sstream>
#include <fstream>
GameSystem::GameSystem() {
    currentUser = nullptr;
    hasTaskManager = false;
    hasMarketManager = false;
    nextUserId = 1;
}

GameSystem::~GameSystem() {
    
    for (User* u : allUsers) {
        delete u;
    }
}

User* GameSystem::findUserByUsername(const std::string& username) const {
    for (User* u : allUsers) {
        if (u->getUsername() == username) return u;
    }
    return nullptr;
}

void GameSystem::registerUser(const std::string& username, const std::string& password, const std::string& type) {
    if (password.length() < 3) {
        std::cout << "Error: Password must be at least 3 characters long.\n";
        return;
    }
    if (findUserByUsername(username) != nullptr) {
        std::cout << "Error: Username already exists.\n";
        return;
    }

    if (type == "TaskManager") {
        if (hasTaskManager) {
            std::cout << "Error: A TaskManager already exists in the system.\n";
            return;
        }
        TaskManager* tm = new TaskManager(username, password, nextUserId++);
        allUsers.push_back(tm);
        hasTaskManager = true;
    }
    else if (type == "MarketManager") {
        if (hasMarketManager) {
            std::cout << "Error: A MarketManager already exists in the system.\n";
            return;
        }
        MarketManager* mm = new MarketManager(username, password, nextUserId++);
        allUsers.push_back(mm);
        hasMarketManager = true;
    }
    else if (type == "Player") {
        Player* p = new Player(username, password, nextUserId++);
        allUsers.push_back(p);
        playersOnly.push_back(p);
    }
    else {
        std::cout << "Error: Invalid user type. Choose Player, TaskManager, or MarketManager.\n";
        return;
    }

    std::cout << "User registered successfully!\n";
}


void GameSystem::login(const std::string& username, const std::string& password) {
    if (currentUser != nullptr) {
        std::cout << "Error: Someone is already logged in. Logout first.\n";
        return;
    }

    User* u = findUserByUsername(username);
    if (u && u->checkPassword(password)) {
        currentUser = u;
        std::cout << "Welcome, " << u->getUsername() << "!\n";
    }
    else {
        std::cout << "Error: Invalid username or password.\n";
    }
}


void GameSystem::logout() {
    if (currentUser == nullptr) {
        std::cout << "Error: No user is currently logged in.\n";
        return;
    }

    currentUser->logout();
    currentUser = nullptr; 

   
    std::cout << "\n========================================\n";
    std::cout << "               BARN BOSS                \n";
    std::cout << "========================================\n";
}


User* GameSystem::getCurrentUser() const { return currentUser; }
void GameSystem::saveGameState(const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cout << "Error: Could not save game to file.\n";
        return;
    }

    out << nextUserId << "\n";
    out << allUsers.size() << "\n";

    for (User* u : allUsers) {
        Player* p = dynamic_cast<Player*>(u);
        TaskManager* tm = dynamic_cast<TaskManager*>(u);
        MarketManager* mm = dynamic_cast<MarketManager*>(u);

        if (p) {
            out << "Player\n";
            out << p->getId() << "\n" << p->getUsername() << "\n" << p->getPassword() << "\n";
            out << p->checkBalance() << "\n" << p->checkScore() << "\n" << p->getCurrentCycle() << "\n";

            for (int i = 1; i <= 8; ++i) {
                out << p->getBarn().getQuantity(idToProductType(i)) << " ";
            }
            out << "\n";
        }
        else if (tm) {
            out << "TaskManager\n";
           
            out << tm->getId() << "\n" << tm->getUsername() << "\n" << tm->getPassword() << "\n";
        }
        else if (mm) {
            out << "MarketManager\n";
            out << mm->getId() << "\n" << mm->getUsername() << "\n" << mm->getPassword() << "\n";
        }
    }

    out.close();
    std::cout << "Game saved successfully.\n";
}
void GameSystem::loadGameState(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cout << "No saved world found. Starting fresh...\n";
        return;
    }

    for (User* u : allUsers) delete u;
    allUsers.clear();
    playersOnly.clear();
    hasTaskManager = false;
    hasMarketManager = false;

    int userCount;
    in >> nextUserId;
    in >> userCount;

    for (int i = 0; i < userCount; ++i) {
        std::string type;
        in >> type;

        if (type == "Player") {
            int id, bal, sco, cycle;
            std::string uname, pass;
            in >> id >> uname >> pass >> bal >> sco >> cycle;

            Player* p = new Player(uname, pass, id);
            p->addBalance(bal - 100);
            p->addScore(sco);

            for (int j = 1; j <= 8; ++j) {
                int qty; in >> qty;
                p->getBarn().addProduct(idToProductType(j), qty);
            }

            allUsers.push_back(p);
            playersOnly.push_back(p);
        }
        else if (type == "TaskManager") {
            int id; std::string uname, pass;
            in >> id >> uname >> pass;

            TaskManager* tm = new TaskManager(uname, pass, id);
            allUsers.push_back(tm);
            hasTaskManager = true;
        }
        else if (type == "MarketManager") {
            int id; std::string uname, pass;

            in >> id >> uname >> pass;
            MarketManager* mm = new MarketManager(uname, pass, id);
            allUsers.push_back(mm);
            hasMarketManager = true;
        }
    }

    in.close();
    std::cout << "Game loaded successfully. Welcome back!\n";
}
void GameSystem::processCommand(const std::string& commandLine) {
    if (commandLine.empty()) return;

    std::stringstream ss(commandLine);
    std::string cmd;
    ss >> cmd;

    if (cmd == "register") {
        std::string uname, pass, type;
        ss >> uname >> pass >> type;
        registerUser(uname, pass, type);
        return;
    }
    if (cmd == "login") {
        std::string uname, pass;
        ss >> uname >> pass;
        login(uname, pass);
        return;
    }
    if (cmd == "showScoreboard") {
        Scoreboard::showScoreboard(playersOnly);
        return;
    }

    if (currentUser == nullptr) {
        std::cout << "Error: You must be logged in to use command '" << cmd << "'.\n";
        return;
    }

    if (cmd == "logout") {
        logout();
        return;
    }
    if (cmd == "profileInfo") {
        currentUser->profileInfo();
        return;
    }
    if (cmd == "changePassword") {
        std::string oldP, newP;
        ss >> oldP >> newP;
        currentUser->changePassword(oldP, newP);
        return;
    }

   
    Player* player = dynamic_cast<Player*>(currentUser);
    TaskManager* tManager = dynamic_cast<TaskManager*>(currentUser);
    MarketManager* mManager = dynamic_cast<MarketManager*>(currentUser);

  
    if (player) {
        if (cmd == "checkBarn") { player->checkBarn(); }
        else if (cmd == "checkFarm") { player->checkFarm(); }
        else if (cmd == "checkBalance") { std::cout << "Current Balance: " << player->checkBalance() << "\n"; }
        else if (cmd == "checkScore") { std::cout << "Current Score: " << player->checkScore() << "\n"; }
        else if (cmd == "openMarketCatalog") { player->openMarketCatalog(market); }
        else if (cmd == "showTaskBoard") { player->showTaskBoard(taskBoard); }
        else if (cmd == "harvest") { player->harvest(); }
        else if (cmd == "expandCropland") { player->expandCropland(); }
        else if (cmd == "expandFarmland") { player->expandFarmland(); }
        else if (cmd == "sowPlant") {
            int id; ss >> id;
            player->sowPlant(id);
        }
        else if (cmd == "addAnimal") {
            int id; ss >> id;
            player->addAnimal(id);
        }
        else if (cmd == "buyItem") {
            int id, qty; ss >> id >> qty;
            player->buyItem(market, id, qty);
        }
        else if (cmd == "sellItem") {
            int id, qty; ss >> id >> qty;
            player->sellItem(market, id, qty);
        }
        else if (cmd == "completeTask") {
            int id; ss >> id;
            player->completeTask(taskBoard, id);
        }
        else {
            std::cout << "Error: Invalid command for Player.\n";
        }
        return;
    }

    if (tManager) {
        if (cmd == "showTasks") { tManager->showTasks(taskBoard); }
        else if (cmd == "addTask") {
            std::string prod; int qty, bal, sco;
            ss >> prod >> qty >> bal >> sco;
            tManager->addTask(taskBoard, prod, qty, bal, sco);
        }
        else if (cmd == "removeTask") {
            int id; ss >> id;
            tManager->removeTask(taskBoard, id);
        }
        else {
            std::cout << "Error: Invalid command for TaskManager.\n";
        }
        return;
    }

  
    if (mManager) {
        if (cmd == "openMarketCatalog") { mManager->openMarketCatalog(market); }
        else if (cmd == "restock") {
            int id, qty; ss >> id >> qty;
            mManager->restock(market, id, qty);
        }
        else if (cmd == "changePrice") {
            int id, price; ss >> id >> price;
            mManager->changePrice(market, id, price);
        }
        else {
            std::cout << "Error: Invalid command for MarketManager.\n";
        }
        return;
    }
}