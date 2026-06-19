#include "Barn.h"
#include <iostream>

Barn::Barn() {
    inventory[ProductType::WHEAT_SEED] = 0;
    inventory[ProductType::CORN_SEED] = 0;
    inventory[ProductType::CHICKEN] = 0;
    inventory[ProductType::COW] = 0;
    inventory[ProductType::WHEAT] = 0;
    inventory[ProductType::CORN] = 0;
    inventory[ProductType::EGG] = 0;
    inventory[ProductType::MILK] = 0;
}

void Barn::addProduct(ProductType type, int quantity) {
    if (type != ProductType::UNKNOWN && quantity > 0) {
        inventory[type] += quantity;
    }
}

bool Barn::removeProduct(ProductType type, int quantity) {
    if (type == ProductType::UNKNOWN || quantity <= 0) return false;

    if (inventory[type] >= quantity) {
        inventory[type] -= quantity;
        return true;
    }
    return false; 
}

int Barn::getQuantity(ProductType type) const {
    auto it = inventory.find(type);
    if (it != inventory.end()) {
        return it->second;
    }
    return 0;
}

void Barn::checkBarn() const {
    std::cout << "=== BARN ===\n";
    std::cout << "Wheat Seed: " << getQuantity(ProductType::WHEAT_SEED) << "\n";
    std::cout << "Corn Seed: " << getQuantity(ProductType::CORN_SEED) << "\n";
    std::cout << "Chicken: " << getQuantity(ProductType::CHICKEN) << "\n";
    std::cout << "Cow: " << getQuantity(ProductType::COW) << "\n";
    std::cout << "Wheat: " << getQuantity(ProductType::WHEAT) << "\n";
    std::cout << "Corn: " << getQuantity(ProductType::CORN) << "\n";
    std::cout << "Egg: " << getQuantity(ProductType::EGG) << "\n";
    std::cout << "Milk: " << getQuantity(ProductType::MILK) << "\n";
}