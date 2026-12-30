#include "FileManager.h"

#include <iostream>

int main() {
    InventoryManager inventory;
    SalesManager sales;

    std::cout << "\n========== SMARTBIZ FILE TEST ==========\n";

    Product oil(
        "P001", "Cooking Oil", "Groceries",
        4500, 5500, 30, 5
    );

    Product sugar(
        "P002", "White Sugar", "Groceries",
        2500, 3000, 20, 5
    );

    inventory.addProduct(oil);
    inventory.addProduct(sugar);

    sales.processSale(inventory, "P001", 3);

    if (FileManager::saveProducts(inventory)) {
        std::cout << "Products saved successfully.\n";
    }

    if (FileManager::saveSales(sales)) {
        std::cout << "Sales saved successfully.\n";
    }

    // Create fresh managers to simulate restarting the application.
    InventoryManager restoredInventory;
    SalesManager restoredSales;

    std::cout << "\n--- Restoring saved records ---\n";

    FileManager::loadProducts(restoredInventory);
    FileManager::loadSales(restoredSales);

    std::cout << "\n--- Restored inventory ---\n";
    restoredInventory.displayAllProducts();

    std::cout << "\n--- Restored sales ---\n";
    restoredSales.displaySales();

    std::cout << "\nFile handling test completed.\n";

    return 0;
}
