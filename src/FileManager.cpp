#include "FileManager.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>

bool FileManager::saveProducts(const InventoryManager& inventory) {
    std::ofstream file("data/products.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not save products.\n";
        return false;
    }

    for (const Product& product : inventory.getProducts()) {
        file << product.getProductID() << '|'
             << product.getName() << '|'
             << product.getCategory() << '|'
             << product.getPurchasePrice() << '|'
             << product.getSellingPrice() << '|'
             << product.getQuantity() << '|'
             << product.getMinimumStock() << '\n';
    }

    if (!file) {
        std::cerr << "Error: Failed while writing products.\n";
        return false;
    }

    return true;
}

bool FileManager::loadProducts(InventoryManager& inventory) {
    std::ifstream file("data/products.txt");

    if (!file.is_open()) {
        std::cout << "No previous product records found.\n";
        return false;
    }

    std::vector<Product> loadedProducts;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);

        std::string id, name, category;
        long long purchasePrice, sellingPrice;
        int quantity, minimumStock;

        if (!std::getline(ss, id, '|') ||
            !std::getline(ss, name, '|') ||
            !std::getline(ss, category, '|') ||
            !(ss >> purchasePrice) ||
            ss.get() != '|' ||
            !(ss >> sellingPrice) ||
            ss.get() != '|' ||
            !(ss >> quantity) ||
            ss.get() != '|' ||
            !(ss >> minimumStock)) {

            std::cerr << "Warning: Skipping invalid product record.\n";
            continue;
        }

        if (id.empty() || name.empty() || category.empty() ||
            purchasePrice < 0 || sellingPrice < 0 ||
            quantity < 0 || minimumStock < 0) {
            std::cerr << "Warning: Invalid product values skipped.\n";
            continue;
        }

        loadedProducts.emplace_back(
            id, name, category,
            purchasePrice, sellingPrice,
            quantity, minimumStock
        );
    }

    inventory.loadProducts(loadedProducts);

    std::cout << loadedProducts.size()
              << " product records loaded.\n";

    return true;
}

bool FileManager::saveSales(const SalesManager& salesManager) {
    std::ofstream file("data/sales.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not save sales.\n";
        return false;
    }

    for (const SaleRecord& sale : salesManager.getSalesRecords()) {
        file << sale.transactionID << '|'
             << sale.productID << '|'
             << sale.productName << '|'
             << sale.dateTime << '|'
             << sale.quantitySold << '|'
             << sale.unitSellingPrice << '|'
             << sale.unitPurchasePrice << '|'
             << sale.totalRevenue << '|'
             << sale.totalProfit << '\n';
    }

    if (!file) {
        std::cerr << "Error: Failed while writing sales.\n";
        return false;
    }

    return true;
}

bool FileManager::loadSales(SalesManager& salesManager) {
    std::ifstream file("data/sales.txt");

    if (!file.is_open()) {
        std::cout << "No previous sales records found.\n";
        return false;
    }

    std::vector<SaleRecord> loadedSales;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        SaleRecord sale;

        if (!(ss >> sale.transactionID) || ss.get() != '|' ||
            !std::getline(ss, sale.productID, '|') ||
            !std::getline(ss, sale.productName, '|') ||
            !std::getline(ss, sale.dateTime, '|') ||
            !(ss >> sale.quantitySold) || ss.get() != '|' ||
            !(ss >> sale.unitSellingPrice) || ss.get() != '|' ||
            !(ss >> sale.unitPurchasePrice) || ss.get() != '|' ||
            !(ss >> sale.totalRevenue) || ss.get() != '|' ||
            !(ss >> sale.totalProfit)) {

            std::cerr << "Warning: Skipping invalid sales record.\n";
            continue;
        }

        if (sale.transactionID <= 0 ||
            sale.productID.empty() ||
            sale.productName.empty() ||
            sale.quantitySold <= 0 ||
            sale.unitSellingPrice < 0 ||
            sale.unitPurchasePrice < 0) {
            std::cerr << "Warning: Invalid sales values skipped.\n";
            continue;
        }

        loadedSales.push_back(sale);
    }

    salesManager.loadSalesRecords(loadedSales);

    std::cout << loadedSales.size()
              << " sales records loaded.\n";

    return true;
}
