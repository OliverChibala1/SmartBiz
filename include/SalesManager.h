#ifndef SALES_MANAGER_H
#define SALES_MANAGER_H

#include "InventoryManager.h"
#include <string>
#include <vector>

struct SaleRecord {
    int transactionID;
    std::string productID;
    std::string productName;
    std::string dateTime;

    int quantitySold;

    long long unitSellingPrice;
    long long unitPurchasePrice;
    long long totalRevenue;
    long long totalProfit;
};

class SalesManager {
private:
    std::vector<SaleRecord> sales;
    int nextTransactionID;

public:
    SalesManager();

    bool processSale(
        InventoryManager& inventory,
        const std::string& productID,
        int quantity
    );

    void displaySales() const;

    long long calculateTotalRevenue() const;
    long long calculateTotalProfit() const;

    int getTotalTransactions() const;
    const std::vector<SaleRecord>& getSalesRecords() const;
    void loadSalesRecords(const std::vector<SaleRecord>& savedSales);
};

#endif
