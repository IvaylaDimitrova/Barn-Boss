#pragma once

#include "ProductType.h"
#include <vector>

struct Task {
    int id;
    ProductType requiredProduct;
    int requiredQuantity;
    int rewardBalance;
    int rewardScore;
};

class TaskBoard {
private:
    std::vector<Task> tasks;
    int nextTaskId;

public:
    TaskBoard(); 

    void showTaskBoard() const; 
    void showTasks() const;     

    void addTask(ProductType product, int quantity, int rewardBalance, int rewardScore);
    bool removeTask(int taskId);

    
    const Task* findTask(int taskId) const;
};