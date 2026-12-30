#include "Reports.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace Reports {
namespace {
std::string today() {
    auto now = std::time(nullptr);
    auto local = std::localtime(&now);
    char date[11]{};
    if (local) std::strftime(date, sizeof date, "%Y-%m-%d", local);
    return date;
}

// Reject invalid calendar dates before using the date as a file name.
std::string readDate() {
    std::string date;
    while (std::cout << "Date (YYYY-MM-DD or Enter for today): " &&
           std::getline(std::cin, date)) {
        if (date.empty()) return today();
        std::tm value{};
        value.tm_isdst = -1;
        std::istringstream input(date);
        input >> std::get_time(&value, "%Y-%m-%d");
        char result[11]{};
        if (!input.fail() && std::mktime(&value) != -1 &&
            std::strftime(result, sizeof result, "%Y-%m-%d", &value) &&
            date == result) return date;
        std::cout << "Invalid date. Try again.\n";
    }
    return {};
}

std::string snapshotPath(const std::string& date) {
    return "data/stock-" + date + ".txt";
}

void stockTable(std::ostream& out, const InventoryManager& inventory,
                const std::string& date) {
    out << "\nDAILY STOCK REPORT  " << date << "\n"
        << "ID        Product                         Stock   Minimum   Status\n";
    int low = 0;
    long long units = 0;
    for (const auto& item : inventory.getProducts()) {
        bool alert = item.getQuantity() <= item.getMinimumStock();
        low += alert;
        units += item.getQuantity();
        out << std::left << std::setw(10) << item.getProductID()
            << std::setw(32) << item.getName() << std::setw(8) << item.getQuantity()
            << std::setw(10) << item.getMinimumStock() << (alert ? "LOW" : "OK") << '\n';
    }
    out << "Products: " << inventory.getProductCount() << "   Units: " << units
        << "   Low stock: " << low << '\n';
}

std::string lower(std::string name) {
    for (char& ch : name) ch = std::tolower(static_cast<unsigned char>(ch));
    return name;
}
}

// Keep the most recent successfully saved balance for each trading date.
void saveSnapshot(const InventoryManager& inventory) {
    auto date = today();
    if (date.empty()) {
        std::cerr << "Local date unavailable. Stock snapshot skipped.\n";
        return;
    }
    std::ofstream file(snapshotPath(date));
    stockTable(file, inventory, date);
    file.close();
    if (!file) std::cerr << "Could not save daily stock snapshot.\n";
}

void dailyStock(const InventoryManager& inventory) {
    auto date = readDate();
    if (date.empty()) return;
    if (date == today()) {
        stockTable(std::cout, inventory, date);
        return;
    }
    std::ifstream file(snapshotPath(date));
    if (file) std::cout << file.rdbuf();
    else std::cout << "No stock snapshot for " << date << ".\n";
}

void dailySales(const SalesManager& sales) {
    auto date = readDate();
    if (date.empty()) return;
    SalesManager daily;
    std::vector<SaleRecord> matches;
    for (const auto& sale : sales.getSalesRecords())
        if (sale.dateTime.substr(0, 10) == date) matches.push_back(sale);
    daily.loadSalesRecords(matches);
    std::cout << "\nDAILY SALES REPORT  " << date << '\n';
    daily.displaySales();
    std::cout << std::fixed << std::setprecision(2)
              << "Transactions: " << daily.getTotalTransactions()
              << "   Revenue: K" << daily.calculateTotalRevenue()/100.0
              << "   Gross profit: K" << daily.calculateTotalProfit()/100.0 << '\n';
}

void sortedProducts(const InventoryManager& inventory) {
    std::cout << "Sort ascending by 1. Name  2. Selling price  3. Quantity: ";
    std::string key;
    std::getline(std::cin, key);
    if (key != "1" && key != "2" && key != "3") {
        std::cout << "Invalid sort option.\n";
        return;
    }
    // Sort a copy so a display preference never changes the saved order.
    auto products = inventory.getProducts();
    std::stable_sort(products.begin(), products.end(), [&](const Product& a, const Product& b) {
        if (key == "1") return lower(a.getName()) < lower(b.getName());
        if (key == "2") return a.getSellingPrice() < b.getSellingPrice();
        return a.getQuantity() < b.getQuantity();
    });
    InventoryManager view;
    view.loadProducts(products);
    view.displayAllProducts();
}
}
