#include "InventoryManager.h"
#include <iostream>

int main() {
    InventoryManager inventory;

    Product oil("P001", "Cooking Oil", "Groceries",
                4500, 5500, 30, 5);

    Product sugar("P002", "White Sugar", "Groceries",
                  2500, 3000, 3, 5);

    Product soap("P003", "Laundry Soap", "Household",
                 1500, 2000, 20, 4);

    std::cout << "\n========== SMARTBIZ INVENTORY TEST ==========\n";

    // Register products
    inventory.addProduct(oil);
    inventory.addProduct(sugar);
    inventory.addProduct(soap);

    // Test duplicate product registration
    std::cout << "\nTesting duplicate registration:\n";
    inventory.addProduct(oil);

    // Display inventory
    inventory.displayAllProducts();

    // Search for a product
    std::cout << "\nSearching for product P002:\n";

    Product* foundProduct = inventory.findProduct("P002");

    if (foundProduct != nullptr) {
        foundProduct->displayProduct();
    } else {
        std::cout << "Product not found.\n";
    }

    // Restock a product
    std::cout << "\nRestocking P002 with 10 units:\n";
    inventory.restockProduct("P002", 10);

    // Display low-stock products
    inventory.displayLowStockProducts();

    std::cout << "\nTotal registered products: "
              << inventory.getProductCount() << '\n';

    std::cout << "\nInventory tests completed!\n";

    return 0;
}
