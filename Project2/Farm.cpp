#include "Farm.h"
#include <iostream>

Farm::Farm() {
    croplandCapacity = 3;
    farmlandCapacity = 3;
}

int Farm::getCroplandCapacity() const { return croplandCapacity; }
int Farm::getFarmlandCapacity() const { return farmlandCapacity; }
int Farm::getCroplandCount() const { return cropland.size(); }
int Farm::getFarmlandCount() const { return farmland.size(); }

void Farm::expandCropland() { croplandCapacity++; }
void Farm::expandFarmland() { farmlandCapacity++; }

bool Farm::sowPlant(ProductType type) {
    if (cropland.size() >= static_cast<size_t>(croplandCapacity)) {
        std::cout << "Cannot plant: Cropland is full.\n";
        return false;
    }

    Plant p;
    p.type = type;
    p.currentCycle = 0;

    if (type == ProductType::WHEAT_SEED) {
        p.requiredCycle = 3;
        p.rewardProduct = ProductType::WHEAT;
    }
    else if (type == ProductType::CORN_SEED) {
        p.requiredCycle = 4;
        p.rewardProduct = ProductType::CORN;
    }
    else {
        return false; 
    }

    cropland.push_back(p);
    return true;
}

bool Farm::addAnimal(ProductType type) {
    if (farmland.size() >= static_cast<size_t>(farmlandCapacity)) {
        std::cout << "Cannot add animal: Farmland is full.\n";
        return false;
    }

    Animal a;
    a.type = type;
    a.currentCycle = 0;

    if (type == ProductType::CHICKEN) {
        a.requiredCycle = 3;
        a.rewardProduct = ProductType::EGG;
    }
    else if (type == ProductType::COW) {
        a.requiredCycle = 5;
        a.rewardProduct = ProductType::MILK;
    }
    else {
        return false;
    }

    farmland.push_back(a);
    return true;
}

void Farm::updateCycles() {
    for (auto& p : cropland) {
        p.currentCycle++;
    }
    for (auto& a : farmland) {
        a.currentCycle++;
    }
}

std::vector<ProductType> Farm::harvest() {
    std::vector<ProductType> harvestedProducts;

    
    for (auto it = cropland.begin(); it != cropland.end(); ) {
        if (it->currentCycle >= it->requiredCycle) {
            harvestedProducts.push_back(it->rewardProduct);
            it = cropland.erase(it); 
        }
        else {
            ++it;
        }
    }

    for (auto it = farmland.begin(); it != farmland.end(); ) {
        if (it->currentCycle >= it->requiredCycle) {
            harvestedProducts.push_back(it->rewardProduct);
            it = farmland.erase(it);
        }
        else {
            ++it;
        }
    }

    return harvestedProducts;
}

void Farm::checkFarm() const {
    std::cout << "=== FARM ===\n";
    std::cout << "Cropland capacity: " << croplandCapacity << " | Free slots: " << (croplandCapacity - cropland.size()) << "\n";
    std::cout << "Farmland capacity: " << farmlandCapacity << " | Free slots: " << (farmlandCapacity - farmland.size()) << "\n";
}