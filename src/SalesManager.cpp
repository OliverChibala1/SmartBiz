#include "SalesManager.h"

#include <iostream>
#include <iomanip>
#include <ctime>

SalesManager::SalesManager()
    : nextTransactionID(1) {
}

bool SalesManager::processSale(
    InventoryManager& inventory,
    const std::string& productID,
    int quantity) {

    if (quantity <= 0) {
        std::cout << "Error: Sale quantity must be greater than zero.\n";
        return false;
    }

    Product* product = inventory.findProduct(productID);

    if (product == nullptr) {
        std::cout << "Error: Product not found.\n";
        return false;
    }

    if (quantity > product->getQuantity()) {
        std::cout << "Error: Insufficient stock available.\n";
        std::cout << "Available stock: "
                  << product->getQuantity() << '\n';
        return false;
    }

    SaleRecord record;

    record.transactionID = nextTransactionID++;
    record.productID = product->getProductID();
    record.productName = product->getName();
    record.quantitySold = quantity;

    record.unitSellingPrice = product->getSellingPrice();
    record.unitPurchasePrice = product->getPurchasePrice();

    record.totalRevenue = record.unitSellingPrice * quantity;

    record.totalProfit =
        (record.unitSellingPrice - record.unitPurchasePrice) * quantity;

    // Record the date and time of the transaction.
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    if (localTime != nullptr) {
        char buffer[30];

        std::strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%d %H:%M:%S",
            localTime
        );

        record.dateTime = buffer;
    } else {
        record.dateTime = "Unknown";
    }

    // Deduct the sold quantity from inventory.
    product->setQuantity(product->getQuantity() - quantity);

    // Store the transaction.
    sales.push_back(record);

    std::cout << "\n========== SALE SUCCESSFUL ==========\n";
    std::cout << "Transaction ID: " << record.transactionID << '\n';
    std::cout << "Product: " << record.productName << '\n';
    std::cout << "Quantity sold: " << record.quantitySold << '\n';

    std::cout << "Total revenue: K"
              << std::fixed << std::setprecision(2)
              << record.totalRevenue / 100.0 << '\n';

    std::cout << "Gross profit: K"
              << record.totalProfit / 100.0 << '\n';

    std::cout << "Remaining stock: "
              << product->getQuantity() << '\n';

    return true;
}

void SalesManager::displaySales() const {
    if (sales.empty()) {
        std::cout << "\nNo sales transactions recorded.\n";
        return;
    }

    std::cout << "\n========== SALES HISTORY ==========\n";

    for (const SaleRecord& sale : sales) {
        std::cout << "\nTransaction ID: " << sale.transactionID << '\n';
        std::cout << "Date: " << sale.dateTime << '\n';
        std::cout << "Product: " << sale.productName
                  << " (" << sale.productID << ")\n";
        std::cout << "Quantity: " << sale.quantitySold << '\n';

        std::cout << "Revenue: K"
                  << std::fixed << std::setprecision(2)
                  << sale.totalRevenue / 100.0 << '\n';

        std::cout << "Gross profit: K"
                  << sale.totalProfit / 100.0 << '\n';
    }
}

long long SalesManager::calculateTotalRevenue() const {
    long long total = 0;

    for (const SaleRecord& sale : sales) {
        total += sale.totalRevenue;
    }

    return total;
}

long long SalesManager::calculateTotalProfit() const {
    long long total = 0;

    for (const SaleRecord& sale : sales) {
        total += sale.totalProfit;
    }

    return total;
}

int SalesManager::getTotalTransactions() const {
    return static_cast<int>(sales.size());
}

const std::vector<SaleRecord>& SalesManager::getSalesRecords() const {
    return sales;
}

void SalesManager::loadSalesRecords(
    const std::vector<SaleRecord>& savedSales) {

    sales = savedSales;
    nextTransactionID = 1;

    for (const SaleRecord& sale : sales) {
        if (sale.transactionID >= nextTransactionID) {
            nextTransactionID = sale.transactionID + 1;
        }
    }
}
