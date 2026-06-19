#include "TaskBoard.h"
#include <iostream>

TaskBoard::TaskBoard() {
    nextTaskId = 1;

    addTask(ProductType::WHEAT, 5, 50, 10);
    addTask(ProductType::MILK, 3, 120, 20);
}

void TaskBoard::showTaskBoard() const {
    std::cout << "=== TASK BOARD ===\n";
    if (tasks.empty()) {
        std::cout << "(No available tasks)\n";
        return;
    }
    for (const auto& t : tasks) {
        std::cout << t.id << ". Deliver " << t.requiredQuantity << " " << productTypeToString(t.requiredProduct)
            << " -> Reward: " << t.rewardBalance << " Balance, " << t.rewardScore << " Score\n";
    }
}

void TaskBoard::showTasks() const {
    std::cout << "=== TASK BOARD ===\n";
    if (tasks.empty()) {
        std::cout << "(No available tasks)\n";
        return;
    }
    for (const auto& t : tasks) {
        std::cout << t.id << ". Deliver " << t.requiredQuantity << " " << productTypeToString(t.requiredProduct)
            << " - Reward: " << t.rewardBalance << " Balance, " << t.rewardScore << " Score\n";
    }
}

void TaskBoard::addTask(ProductType product, int quantity, int rewardBalance, int rewardScore) {
    if (product == ProductType::UNKNOWN || quantity <= 0 || rewardBalance < 0 || rewardScore < 0) {
        std::cout << "Error: Invalid task parameters.\n";
        return;
    }

    Task t;
    t.id = nextTaskId++;
    t.requiredProduct = product;
    t.requiredQuantity = quantity;
    t.rewardBalance = rewardBalance;
    t.rewardScore = rewardScore;

    tasks.push_back(t);
}

bool TaskBoard::removeTask(int taskId) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->id == taskId) {
            tasks.erase(it);
            return true;
        }
    }
    return false;
}

const Task* TaskBoard::findTask(int taskId) const {
    for (const auto& t : tasks) {
        if (t.id == taskId) {
            return &t;
        }
    }
    return nullptr;
}