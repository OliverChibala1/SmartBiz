#include "Product.h"
#include <iostream>
#include <iomanip>

Product::Product()
    : purchasePrice(0),
      sellingPrice(0),
      quantity(0),
      minimumStock(0) {
}

Product::Product(const std::string& id,
                 const std::string& productName,
                 const std::string& productCategory,
                 long long costPrice,
                 long long salePrice,
                 int stock,
                 int minStock)
    : productID(id),
      name(productName),
      category(productCategory),
      purchasePrice(costPrice),
      sellingPrice(salePrice),
      quantity(stock),
      minimumStock(minStock) {
}

std::string Product::getProductID() const {
    return productID;
}

std::string Product::getName() const {
    return name;
}

std::string Product::getCategory() const {
    return category;
}

long long Product::getPurchasePrice() const {
    return purchasePrice;
}

long long Product::getSellingPrice() const {
    return sellingPrice;
}

int Product::getQuantity() const {
    return quantity;
}

int Product::getMinimumStock() const {
    return minimumStock;
}

void Product::setName(const std::string& newName) {
    name = newName;
}

void Product::setCategory(const std::string& newCategory) {
    category = newCategory;
}

void Product::setPurchasePrice(long long price) {
    if (price >= 0) {
        purchasePrice = price;
    }
}

void Product::setSellingPrice(long long price) {
    if (price >= 0) {
        sellingPrice = price;
    }
}

void Product::setQuantity(int newQuantity) {
    if (newQuantity >= 0) {
        quantity = newQuantity;
    }
}

void Product::setMinimumStock(int minStock) {
    if (minStock >= 0) {
        minimumStock = minStock;
    }
}

void Product::displayProduct() const {
    std::cout << std::left
              << std::setw(10) << productID
              << std::setw(22) << name
              << std::setw(16) << category
              << "K" << std::fixed << std::setprecision(2)
              << purchasePrice / 100.0 << "       "
              << "K" << sellingPrice / 100.0 << "       "
              << quantity << '\n';
}
