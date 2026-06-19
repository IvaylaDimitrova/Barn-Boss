#pragma once
#include <string>

enum class ProductType {
    WHEAT_SEED = 1,
    CORN_SEED = 2,
    CHICKEN = 3,
    COW = 4,
    WHEAT = 5,
    CORN = 6,
    EGG = 7,
    MILK = 8,
    UNKNOWN = 0
};

std::string productTypeToString(ProductType type);
ProductType stringToProductType(const std::string& str);
ProductType idToProductType(int id);

