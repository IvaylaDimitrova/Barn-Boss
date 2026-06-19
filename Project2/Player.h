#pragma once
#include "User.h"
#include "Barn.h"
#include "Farm.h"
#include "Market.h"
#include "TaskBoard.h"
class Player : public User {
private:
    Barn barn;
    Farm farm;
    int balance;
    int score;
    int currentCycle; 

public:
    Player(const std::string& username, const std::string& password, int id);

   
    int checkBalance() const;
    int checkScore() const;
    void addBalance(int amount);
    void addScore(int amount);
    int getCurrentCycle() const;
    Barn& getBarn();
    const Barn& getBarn() const;
    
    void checkBarn() const;
    void checkFarm() const;
    void profileInfo() const override; 

    
    void expandCropland();
    void expandFarmland();
    void sowPlant(int seedId);
    void addAnimal(int animalId);
    void harvest();

   
    void openMarketCatalog(Market& market) const;
    void buyItem(Market& market, int productId, int quantity);
    void sellItem(Market& market, int productId, int quantity);

    void showTaskBoard(const TaskBoard& taskBoard) const;
    void completeTask( TaskBoard& taskBoard,int taskId);
};