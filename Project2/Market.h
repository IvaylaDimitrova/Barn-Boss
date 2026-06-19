#pragma once
#include "ProductType.h"
#include <map>

struct MarketItem {
    int quantity;
    int price; 
};

class Market {
private:
    std::map<ProductType, MarketItem> catalog;

public:
    Market(); 

    void openMarketCatalog() const;

    bool hasEnoughQuantity(ProductType type, int quantity) const;
    int getPrice(ProductType type) const;

    void decreaseQuantity(ProductType type, int quantity);
    void increaseQuantity(ProductType type, int quantity);

    void restock(ProductType type, int quantity);
    void changePrice(ProductType type, int newPrice);
};
