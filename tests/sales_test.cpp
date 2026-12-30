#include "InventoryManager.h"
#include "SalesManager.h"

#include <iostream>
#include <iomanip>

int main() {
    InventoryManager inventory;
    SalesManager salesManager;

    // Register sample products.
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

    // Display initial inventory.
    inventory.displayAllProducts();

    // Process a valid sale.
    std::cout << "\n--- TEST 1: Valid sale ---\n";
    salesManager.processSale(inventory, "P001", 3);

    // Test insufficient stock.
    std::cout << "\n--- TEST 2: Insufficient stock ---\n";
    salesManager.processSale(inventory, "P001", 100);

    // Test invalid quantity.
    std::cout << "\n--- TEST 3: Invalid quantity ---\n";
    salesManager.processSale(inventory, "P001", 0);

    // Test product not found.
    std::cout << "\n--- TEST 4: Unknown product ---\n";
    salesManager.processSale(inventory, "P999", 2);

    // Display sales history.
    salesManager.displaySales();

    // Display financial summary.
    std::cout << "\n========== FINANCIAL SUMMARY ==========\n";

    std::cout << "Total transactions: "
              << salesManager.getTotalTransactions() << '\n';

    std::cout << "Total revenue: K"
              << std::fixed << std::setprecision(2)
              << salesManager.calculateTotalRevenue() / 100.0 << '\n';

    std::cout << "Total gross profit: K"
              << salesManager.calculateTotalProfit() / 100.0 << '\n';

    // Confirm stock deduction.
    std::cout << "\n========== UPDATED INVENTORY ==========\n";
    inventory.displayAllProducts();

    return 0;
}
