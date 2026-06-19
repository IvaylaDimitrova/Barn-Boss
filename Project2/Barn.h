#pragma once
#include "ProductType.h"
#include <map>

class Barn {
private:
    std::map<ProductType, int> inventory;

public:
    Barn(); 

    void addProduct(ProductType type, int quantity);
    bool removeProduct(ProductType type, int quantity);
    int getQuantity(ProductType type) const;

    void checkBarn() const; 
};