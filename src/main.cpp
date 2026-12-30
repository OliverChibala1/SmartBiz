#include "Product.h"
#include "Reports.h"
#include "InventoryManager.h"
#include "SalesManager.h"
#include "FileManager.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>

bool saveInventory(const InventoryManager& inventory) {
    if (!FileManager::saveProducts(inventory)) return false;
    Reports::saveSnapshot(inventory);
    return true;
}

// Display money in Zambian Kwacha.
void displayMoney(long long amount) {
    std::cout << "K" << std::fixed << std::setprecision(2)
              << amount / 100.0;
}

// Read a non-empty string.
std::string readText(const std::string& prompt) {
    std::string value;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);

        if (value.empty() || value.find('|') != std::string::npos) {
            std::cout << "Invalid input. Enter a non-empty value "
                         "without the | character.\n";
            continue;
        }

        return value;
    }
}

// Read and validate an integer.
int readInteger(const std::string& prompt, int minimum = 0) {
    std::string input;
    int value;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        std::stringstream ss(input);

        if (ss >> value && ss.eof() && value >= minimum) {
            return value;
        }

        std::cout << "Invalid input. Enter a whole number "
                  << "of at least " << minimum << ".\n";
    }
}

// Read money and convert it into ngwee.
// Example: 45.50 becomes 4550.
long long readMoney(const std::string& prompt) {
    std::string input;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        std::stringstream ss(input);
        double amount;
        char extra;

        if ((ss >> amount) && !(ss >> extra) &&
            amount >= 0 && amount <= 90000000000.0) {

            double cents = amount * 100.0;
            long long ngwee = static_cast<long long>(cents + 0.5);

            if (std::abs(cents - ngwee) < 0.000001) {
                return ngwee;
            }
        }

        std::cout << "Invalid amount. Enter a valid amount, "
                     "for example 45.50.\n";
    }
}

// Display the main menu.
void displayMainMenu() {
    std::cout << "\n";
    std::cout << "============================================\n";
    std::cout << "             SMARTBIZ SYSTEM                \n";
    std::cout << "     SMALL BUSINESS SALES & STOCK           \n";
    std::cout << "============================================\n";
    std::cout << "1. Register Product\n";
    std::cout << "2. View All Products\n";
    std::cout << "3. Search Product\n";
    std::cout << "4. Restock Product\n";
    std::cout << "5. Low Stock Alerts\n";
    std::cout << "6. Process Sale\n";
    std::cout << "7. View Sales History\n";
    std::cout << "8. Financial Summary\n";
    std::cout << "9. Save Records\n";
    std::cout << "10. Daily Sales Report\n";
    std::cout << "11. Daily Stock Report\n";
    std::cout << "12. Sort Products\n";
    std::cout << "0. Exit\n";
    std::cout << "============================================\n";
}

// Register a new product.
void registerProduct(InventoryManager& inventory) {
    std::cout << "\n========== REGISTER PRODUCT ==========\n";

    std::string id = readText("Product ID: ");
    std::string name = readText("Product name: ");
    std::string category = readText("Category: ");

    long long purchasePrice = readMoney("Purchase price (K): ");
    long long sellingPrice = readMoney("Selling price (K): ");

    int quantity = readInteger("Initial stock quantity: ");
    int minimumStock = readInteger("Minimum stock level: ");

    if (sellingPrice < purchasePrice) {
        std::cout << "Warning: Selling price is below purchase price.\n";
    }

    Product product(
        id, name, category,
        purchasePrice, sellingPrice,
        quantity, minimumStock
    );

    if (inventory.addProduct(product)) {
        saveInventory(inventory);
    }
}

// Search for a product.
void searchProduct(InventoryManager& inventory) {
    std::cout << "\n========== SEARCH PRODUCT ==========\n";

    std::string id = readText("Enter product ID: ");

    Product* product = inventory.findProduct(id);

    if (product == nullptr) {
        std::cout << "Product not found.\n";
        return;
    }

    std::cout << "\nProduct found:\n";
    product->displayProduct();
}

// Restock an existing product.
void restockProduct(InventoryManager& inventory) {
    std::cout << "\n========== RESTOCK PRODUCT ==========\n";

    std::string id = readText("Enter product ID: ");
    int quantity = readInteger("Quantity to add: ", 1);

    if (inventory.restockProduct(id, quantity)) {
        saveInventory(inventory);
    }
}

// Process a customer sale.
void processSale(
    InventoryManager& inventory,
    SalesManager& sales
) {
    std::cout << "\n========== PROCESS SALE ==========\n";

    std::string id = readText("Enter product ID: ");
    int quantity = readInteger("Quantity to sell: ", 1);

    if (sales.processSale(inventory, id, quantity)) {
        saveInventory(inventory);
        FileManager::saveSales(sales);
    }
}

// Display the financial summary.
void displayFinancialSummary(const SalesManager& sales) {
    std::cout << "\n========== FINANCIAL SUMMARY ==========\n";

    std::cout << "Total transactions: "
              << sales.getTotalTransactions() << '\n';

    std::cout << "Total revenue: ";
    displayMoney(sales.calculateTotalRevenue());

    std::cout << "\nTotal gross profit: ";
    displayMoney(sales.calculateTotalProfit());

    std::cout << "\n=======================================\n";
}

int main() {
    InventoryManager inventory;
    SalesManager sales;

    std::cout << "\nLoading SmartBiz records...\n";

    FileManager::loadProducts(inventory);
    FileManager::loadSales(sales);

    int choice;

    do {
        displayMainMenu();

        choice = readInteger("Select an option: ");

        switch (choice) {
            case 1:
                registerProduct(inventory);
                break;

            case 2:
                inventory.displayAllProducts();
                break;

            case 3:
                searchProduct(inventory);
                break;

            case 4:
                restockProduct(inventory);
                break;

            case 5:
                inventory.displayLowStockProducts();
                break;

            case 6:
                processSale(inventory, sales);
                break;

            case 7:
                sales.displaySales();
                break;

            case 8:
                displayFinancialSummary(sales);
                break;

            case 9:
                if (saveInventory(inventory) &&
                    FileManager::saveSales(sales)) {
                    std::cout << "All records saved successfully.\n";
                }
                break;

            case 10:
                Reports::dailySales(sales);
                break;
            case 11:
                Reports::dailyStock(inventory);
                break;
            case 12:
                Reports::sortedProducts(inventory);
                break;
            case 0:
                saveInventory(inventory);
                FileManager::saveSales(sales);
                std::cout << "\nThank you for using SmartBiz!\n";
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Invalid menu option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
