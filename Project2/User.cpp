#include "User.h"
#include <iostream>

int User::nextId = 1;

User::User(const std::string& username, const std::string& password, int id)
    : username(username), password(password), id(id) {
}

int User::getId() const { return id; }
std::string User::getUsername() const { return username; }

std::string User::getPassword() const
{
    return password;
}

void User::logout() {
    std::cout << "User " << username << " logged out successfully.\n";
}

bool User::changePassword(const std::string& oldPassword, const std::string& newPassword) {
    if (this->password != oldPassword) {
        std::cout << "Error: Incorrect old password.\n";
        return false;
    }
    if (newPassword.length() < 3) {
        std::cout << "Error: New password must be at least 3 characters long.\n";
        return false;
    }
    this->password = newPassword;
    std::cout << "Password changed successfully!\n";
    return true;
}

void User::profileInfo() const {
    std::cout << "ID: " << id << "\n";
    std::cout << "Username: " << username << "\n";
}

bool User::checkPassword(const std::string& inputPassword) const {
    return this->password == inputPassword;
}

TaskManager::TaskManager(const std::string& username, const std::string& password, int id)
    : User(username, password, id) {
}
void TaskManager::profileInfo() const {
    User::profileInfo();
    std::cout << "Type: TaskManager\n";
}

void TaskManager::showTasks(const TaskBoard& taskBoard) const {
    taskBoard.showTasks();
}

void TaskManager::addTask(TaskBoard& taskBoard, const std::string& productStr, int quantity, int rewardBalance, int rewardScore) {
    ProductType type = stringToProductType(productStr);
    if (type == ProductType::UNKNOWN) {
        std::cout << "Error: Unknown product type '" << productStr << "'.\n";
        return;
    }
    taskBoard.addTask(type, quantity, rewardBalance, rewardScore);
    std::cout << "Task added successfully!\n";
}

void TaskManager::removeTask(TaskBoard& taskBoard, int taskId) {
    if (taskBoard.removeTask(taskId)) {
        std::cout << "Task removed successfully!\n";
    }
    else {
        std::cout << "Error: Task not found.\n";
    }
}

MarketManager::MarketManager(const std::string& username, const std::string& password, int id)
    : User(username, password, id) {
}
void MarketManager::profileInfo() const {
    User::profileInfo();
    std::cout << "Type: MarketManager\n";
}
void MarketManager::openMarketCatalog(Market& market) const {
    market.openMarketCatalog();
}

void MarketManager::restock(Market& market, int productId, int quantity) {
    ProductType type = idToProductType(productId);
    market.restock(type, quantity);
}

void MarketManager::changePrice(Market& market, int productId, double newPrice) {
    ProductType type = idToProductType(productId);
    market.changePrice(type, newPrice);
}
