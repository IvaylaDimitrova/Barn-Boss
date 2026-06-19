#pragma once


#include <string>
#include "Market.h"
#include "TaskBoard.h"

class User {
private:
    int id;
    std::string username;
    std::string password;
    static int nextId; 

public:
    User(const std::string& username, const std::string& password,int id);
    virtual ~User() = default; 
    int getId() const;
    std::string getUsername() const;
    std::string getPassword() const;
    void logout();
    bool changePassword(const std::string& oldPassword, const std::string& newPassword);
    virtual void profileInfo() const;
    bool checkPassword(const std::string& inputPassword) const;
};

class TaskManager : public User {
public:
    TaskManager(const std::string& username, const std::string& password, int id);

    void showTasks(const TaskBoard& taskBoard) const;
    void addTask(TaskBoard& taskBoard,const std::string& requiredProduct, int quantity, int rewardBalance, int rewardScore);
    void removeTask( TaskBoard& taskBoard,int taskId);

    void profileInfo() const override; 
};


class MarketManager : public User {
public:
    MarketManager(const std::string& username, const std::string& password,int id);

    void openMarketCatalog(Market& market) const;
    void restock(Market& market,int productId, int quantity);
    void changePrice(Market& market, int productId, double newPrice);

    void profileInfo() const override; 
};
