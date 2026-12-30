#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "InventoryManager.h"
#include "SalesManager.h"

class FileManager {
public:
    static bool saveProducts(const InventoryManager& inventory);
    static bool loadProducts(InventoryManager& inventory);

    static bool saveSales(const SalesManager& salesManager);
    static bool loadSales(SalesManager& salesManager);
};

#endif
