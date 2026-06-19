#include "Market.h"
#include <iostream>
#include <iomanip>

Market::Market() {
    catalog[ProductType::WHEAT_SEED] = { 20, 10 };
    catalog[ProductType::CORN_SEED] = { 20, 15 };
    catalog[ProductType::CHICKEN] = { 10, 25 };
    catalog[ProductType::COW] = { 5,  50 };
    catalog[ProductType::WHEAT] = { 20, 15 };
    catalog[ProductType::CORN] = { 20, 20 };
    catalog[ProductType::EGG] = { 15, 30 };
    catalog[ProductType::MILK] = { 10, 60 };
}

void Market::openMarketCatalog() const {
    std::cout << "=== MARKET CATALOG ===\n";
    for (int i = 1; i <= 8; ++i) {
        ProductType type = idToProductType(i);
        auto it = catalog.find(type);
        if (it != catalog.end()) {
            std::cout << i << ". " << std::left << std::setw(12) << productTypeToString(type)
                << " | Qty: " << std::setw(3) << it->second.quantity
                << " | Price: " << it->second.price << "\n";
        }
    }
}

bool Market::hasEnoughQuantity(ProductType type, int quantity) const {
    auto it = catalog.find(type);
    if (it != catalog.end()) {
        return it->second.quantity >= quantity;
    }
    return false;
}

int Market::getPrice(ProductType type) const {
    auto it = catalog.find(type);
    if (it != catalog.end()) {
        return it->second.price;
    }
    return 0;
}

void Market::decreaseQuantity(ProductType type, int quantity) {
    if (catalog.find(type) != catalog.end()) {
        catalog[type].quantity -= quantity;
        if (catalog[type].quantity < 0) catalog[type].quantity = 0;
    }
}

void Market::increaseQuantity(ProductType type, int quantity) {
    if (catalog.find(type) != catalog.end()) {
        catalog[type].quantity += quantity;
    }
}

void Market::restock(ProductType type, int quantity) {
    if (type == ProductType::UNKNOWN || quantity <= 0) {
        std::cout << "Error: Invalid product or quantity for restock.\n";
        return;
    }
    catalog[type].quantity += quantity;
    std::cout << "Product " << productTypeToString(type) << " restocked successfully by " << quantity << " units.\n";
}

void Market::changePrice(ProductType type, int newPrice) {
    if (type == ProductType::UNKNOWN || newPrice <= 0) {
        std::cout << "Error: Invalid product or price.\n";
        return;
    }
    catalog[type].price = newPrice;
    std::cout << "Price of " << productTypeToString(type) << " changed successfully to " << newPrice << ".\n";
}