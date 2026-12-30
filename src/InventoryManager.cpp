#include "InventoryManager.h"
#include <iostream>

bool InventoryManager::addProduct(const Product& product) {
    if (findProduct(product.getProductID()) != nullptr) {
        std::cout << "Error: Product ID already exists.\n";
        return false;
    }

    products.push_back(product);

    std::cout << "Product registered successfully!\n";
    return true;
}

Product* InventoryManager::findProduct(const std::string& productID) {
    for (Product& product : products) {
        if (product.getProductID() == productID) {
            return &product;
        }
    }

    return nullptr;
}

void InventoryManager::displayAllProducts() const {
    if (products.empty()) {
        std::cout << "No products registered yet.\n";
        return;
    }

    std::cout << "\n========== SMARTBIZ INVENTORY ==========\n";

    std::cout << "ID        "
              << "PRODUCT NAME          "
              << "CATEGORY        "
              << "PURCHASE      "
              << "SELLING       "
              << "STOCK\n";

    std::cout << "-------------------------------------------------------------\n";

    for (const Product& product : products) {
        product.displayProduct();
    }

    std::cout << "\nTotal products: " << products.size() << '\n';
}

bool InventoryManager::restockProduct(
    const std::string& productID, int quantity) {

    if (quantity <= 0) {
        std::cout << "Error: Restock quantity must be greater than zero.\n";
        return false;
    }

    Product* product = findProduct(productID);

    if (product == nullptr) {
        std::cout << "Error: Product not found.\n";
        return false;
    }

    product->setQuantity(product->getQuantity() + quantity);

    std::cout << "Stock updated successfully!\n";
    std::cout << "New stock quantity: " << product->getQuantity() << '\n';

    return true;
}

void InventoryManager::displayLowStockProducts() const {
    bool found = false;

    std::cout << "\n========== LOW STOCK ALERTS ==========\n";

    for (const Product& product : products) {
        if (product.getQuantity() <= product.getMinimumStock()) {
            product.displayProduct();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No products are currently low on stock.\n";
    }
}

int InventoryManager::getProductCount() const {
    return static_cast<int>(products.size());
}

const std::vector<Product>& InventoryManager::getProducts() const {
    return products;
}

void InventoryManager::loadProducts(
    const std::vector<Product>& savedProducts) {
    products = savedProducts;
}
