#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "Product.h"
#include <vector>

class InventoryManager {
private:
    std::vector<Product> products;

public:
    bool addProduct(const Product& product);

    Product* findProduct(const std::string& productID);

    void displayAllProducts() const;

    bool restockProduct(const std::string& productID, int quantity);

    void displayLowStockProducts() const;

    int getProductCount() const;
    const std::vector<Product>& getProducts() const;
    void loadProducts(const std::vector<Product>& savedProducts);
};

#endif
