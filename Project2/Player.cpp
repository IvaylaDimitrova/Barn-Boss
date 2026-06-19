#include "Player.h"
#include <iostream>

Player::Player(const std::string& username, const std::string& password, int id)
    : User(username, password,id) {
    balance = 100;
    score = 0;
    currentCycle = 0;
}

int Player::checkBalance() const { return balance; }
int Player::checkScore() const { return score; }
int Player::getCurrentCycle() const { return currentCycle; }

void Player::addBalance(int amount) { balance += amount; }
void Player::addScore(int amount) { score += amount; }

void Player::checkBarn() const {
    barn.checkBarn();
}

void Player::checkFarm() const {
    farm.checkFarm();
}

void Player::profileInfo() const {
    std::cout << "ID: " << getId() << "\n";
    std::cout << "Username: " << getUsername() << "\n";
    std::cout << "Type: Player\n";
    std::cout << "Balance: " << balance << "\n";
    std::cout << "Score: " << score << "\n";
}

void Player::expandCropland() {
    int currentCapacity = farm.getCroplandCapacity();
    int cost = 50 * currentCapacity;
    int requiredScore = currentCapacity * 10;

    if (score < requiredScore) {
        std::cout << "Cannot expand: Required Score is " << requiredScore << " (You have " << score << ").\n";
        return;
    }
    if (balance < cost) {
        std::cout << "Cannot expand: Not enough balance. Cost is " << cost << ".\n";
        return;
    }

    balance -= cost;
    farm.expandCropland();
    currentCycle++; 
    farm.updateCycles();
    std::cout << "Cropland expanded successfully! Current capacity: " << farm.getCroplandCapacity() << "\n";
}

void Player::expandFarmland() {
    int currentCapacity = farm.getFarmlandCapacity();
    int cost = 50 * currentCapacity;
    int requiredScore = currentCapacity * 10;

    if (score < requiredScore) {
        std::cout << "Cannot expand: Required Score is " << requiredScore << " (You have " << score << ").\n";
        return;
    }
    if (balance < cost) {
        std::cout << "Cannot expand: Not enough balance. Cost is " << cost << ".\n";
        return;
    }

    balance -= cost;
    farm.expandFarmland();
    currentCycle++;
    farm.updateCycles();
    std::cout << "Farmland expanded successfully! Current capacity: " << farm.getFarmlandCapacity() << "\n";
}

void Player::sowPlant(int seedId) {
    ProductType type = idToProductType(seedId);
    if (type != ProductType::WHEAT_SEED && type != ProductType::CORN_SEED) {
        std::cout << "Error: Invalid seed ID.\n";
        return;
    }

    if (barn.getQuantity(type) < 1) {
        std::cout << "Cannot plant: You don't have " << productTypeToString(type) << " in your barn.\n";
        return;
    }

    if (farm.sowPlant(type)) {
        barn.removeProduct(type, 1);
        currentCycle++;
        farm.updateCycles();
        std::cout << "Plants planted successfully!\n";
    }
}

void Player::addAnimal(int animalId) {
    ProductType type = idToProductType(animalId);
    if (type != ProductType::CHICKEN && type != ProductType::COW) {
        std::cout << "Error: Invalid animal ID.\n";
        return;
    }

    if (barn.getQuantity(type) < 1) {
        std::cout << "Cannot add: You don't have " << productTypeToString(type) << " in your barn.\n";
        return;
    }

    if (farm.addAnimal(type)) {
        barn.removeProduct(type, 1);
        currentCycle++;
        farm.updateCycles();
        std::cout << "Animals added successfully!\n";
    }
}

void Player::harvest() {
  
    std::vector<ProductType> products = farm.harvest();

    if (products.empty()) {
        std::cout << "Harvest completed! No products were ready.\n";
    }
    else {
        for (ProductType p : products) {
            barn.addProduct(p, 1);
        }
        std::cout << "Harvest completed!\n";
    }

    currentCycle++;
    farm.updateCycles();
}

Barn& Player::getBarn() {
    return barn;
}

const Barn& Player::getBarn() const {
    return barn;
}


void Player::openMarketCatalog(Market& market) const {
    market.openMarketCatalog();
    
}

void Player::buyItem(Market& market, int productId, int quantity) {
    ProductType type = idToProductType(productId);
    if (type == ProductType::UNKNOWN || quantity <= 0) {
        std::cout << "Error: Invalid product or quantity.\n";
        return;
    }

  
    if (!market.hasEnoughQuantity(type, quantity)) {
        std::cout << "Cannot buy: Not enough quantity on the market.\n";
        return;
    }

  
    int totalCost = market.getPrice(type) * quantity;
    if (balance < totalCost) {
        std::cout << "Cannot buy: Not enough balance. Total cost is " << totalCost << ".\n";
        return;
    }


    balance -= totalCost;
    market.decreaseQuantity(type, quantity);
    barn.addProduct(type, quantity);

   
    currentCycle++;
    farm.updateCycles();
    std::cout << "The purchase was successful!\n";
}

void Player::sellItem(Market& market, int productId, int quantity) {
    ProductType type = idToProductType(productId);
    if (type == ProductType::UNKNOWN || quantity <= 0) {
        std::cout << "Error: Invalid product or quantity.\n";
        return;
    }

    
    if (barn.getQuantity(type) < quantity) {
        std::cout << "Cannot sell: You don't have enough quantity in your barn.\n";
        return;
    }

    int totalEarnings = market.getPrice(type) * quantity;
    balance += totalEarnings;

    barn.removeProduct(type, quantity);
    market.increaseQuantity(type, quantity);
 

    currentCycle++;
    farm.updateCycles();
    std::cout << "The sale was successful!\n";
}

void Player::showTaskBoard(const TaskBoard& taskBoard) const {
    taskBoard.showTaskBoard();
   
}

void Player::completeTask(TaskBoard& taskBoard, int taskId) {
    const Task* task = taskBoard.findTask(taskId);
    if (!task) {
        std::cout << "Error: Task with ID " << taskId << " not found.\n";
        return;
    }

   
    if (barn.getQuantity(task->requiredProduct) < task->requiredQuantity) {
        std::cout << "Cannot complete task: You don't have enough "
            << productTypeToString(task->requiredProduct) << " in your barn.\n";
        return;
    }

    barn.removeProduct(task->requiredProduct, task->requiredQuantity);

   
    balance += task->rewardBalance;
    score += task->rewardScore;

    taskBoard.removeTask(taskId);

    currentCycle++;
    farm.updateCycles();
    std::cout << "Task completed successfully! You received " << task->rewardBalance
        << " Balance and " << task->rewardScore << " Score.\n";
}