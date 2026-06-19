#include "ProductType.h"

std::string productTypeToString(ProductType type) {
    switch (type) {
    case ProductType::WHEAT_SEED: return "Wheat Seed";
    case ProductType::CORN_SEED:  return "Corn Seed";
    case ProductType::CHICKEN:    return "Chicken";
    case ProductType::COW:        return "Cow";
    case ProductType::WHEAT:      return "Wheat";
    case ProductType::CORN:       return "Corn";
    case ProductType::EGG:        return "Egg";
    case ProductType::MILK:       return "Milk";
    default:                      return "Unknown";
    }
}

ProductType stringToProductType(const std::string& str) {
    if (str == "Wheat Seed") return ProductType::WHEAT_SEED;
    if (str == "Corn Seed")  return ProductType::CORN_SEED;
    if (str == "Chicken")    return ProductType::CHICKEN;
    if (str == "Cow")        return ProductType::COW;
    if (str == "Wheat")      return ProductType::WHEAT;
    if (str == "Corn")       return ProductType::CORN;
    if (str == "Egg")        return ProductType::EGG;
    if (str == "Milk")       return ProductType::MILK;
    return ProductType::UNKNOWN;
}

ProductType idToProductType(int id) {
    if (id >= 1 && id <= 8) {
        return static_cast<ProductType>(id);
    }
    return ProductType::UNKNOWN;
}