#pragma once
#include "SalesManager.h"

namespace Reports {
void dailySales(const SalesManager& sales);
void dailyStock(const InventoryManager& inventory);
void sortedProducts(const InventoryManager& inventory);
void saveSnapshot(const InventoryManager& inventory);
}
