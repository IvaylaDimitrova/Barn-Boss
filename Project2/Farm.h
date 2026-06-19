#pragma once
#include "ProductType.h"
#include <vector>

struct Plant {
    ProductType type;
    int currentCycle = 0;
    int requiredCycle = 0;
    ProductType rewardProduct;
};

struct Animal {
    ProductType type;
    int currentCycle = 0;
    int requiredCycle = 0;
    ProductType rewardProduct;
};

class Farm {
private:
    std::vector<Plant> cropland;
    std::vector<Animal> farmland;
    int croplandCapacity;
    int farmlandCapacity;

public:
    Farm();

    int getCroplandCapacity() const;
    int getFarmlandCapacity() const;
    int getCroplandCount() const;
    int getFarmlandCount() const;

    void expandCropland();
    void expandFarmland();

    bool sowPlant(ProductType type);
    bool addAnimal(ProductType type);

    std::vector<ProductType> harvest();

   
    void updateCycles();

    void checkFarm() const;
};